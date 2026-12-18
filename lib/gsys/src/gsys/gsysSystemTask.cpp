#include <gsys/gsysSystemTask.h>

#include <common/aglDrawContext.h>
#include <common/aglGPUCache.h>
#include <common/aglInitialize.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <driver/aglNVNMgr.h>
#include <fctr/aglGPUStressChecker.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysApplicationPackage.h>
#include <gsys/gsysDebugCtrl.h>
#include <gsys/gsysLogMgr.h>
#include <gsys/gsysModelMgr.h>
#include <gsys/gsysModelResource.h>
#include <gsys/gsysModelSharedResource.h>
#include <gsys/gsysModelViewInfo.h>
#include <gsys/gsysModelWorkBuffer.h>
#include <gsys/gsysORUtil.h>
#include <gsys/gsysParticleMgr.h>
#include <gsys/gsysProcessMeter.h>
#include <gsys/gsysResourceEditor.h>
#include <gsys/gsysShaderHolder.h>
#include <heap/seadHeapMgr.h>
#include <lyr/aglRenderDisplay.h>
#include <lyr/aglRenderInfo.h>
#include <mc/seadJobQueue.h>
#include <prim/seadDelegate.h>
#include <resource/seadArchiveRes.h>
#include <utility/aglDebugPrimitiveMgr.h>
#include <utility/aglDevTools.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglScreenShotMgr.h>

#include "KingSystem/Graphics/aglRenderer.h"

namespace gsys {

namespace {
/// The bits of mFlags that decide who updates the GPU.
constexpr u32 cGPUUpdateMask =
    SystemTask::Flag_WaitDrawDoneCallback | SystemTask::Flag_UpdateGPUAfterFFLDraw;
}  // namespace

SystemTask* SystemTask::sInstance = nullptr;

void SystemTask::setInstance(SystemTask* instance) {
    if (sInstance)
        return;

    sInstance = instance;
    instance->mIsCreated = true;
}

SystemTask::CreateArg::CreateArg()
    : _08(0), mHeap(nullptr), mDebugHeap(nullptr),
      mDisplaySize{sead::Vector2i(1280, 720), sead::Vector2i(1280, 720)},
      mFrameBufferSize{sead::Vector2i(1280, 720), sead::Vector2i(854, 480)},
      mWorkHeapSize(0x800000), mDynamicTextureAllocSize(0x4000000),
      mDynamicTextureHeapSize(0x2000000), mDynamicUniformBlockHeapSize(0x100000), _60(0x400000),
      _68(0x200000), mMinBlockSize(0x10000), mCreateModelSystem(true), mCreateParticleSystem(true),
      mEnableGammaCorrect(false), mCreateScreenShotSystem(false), _7c(true), _7d(true),
      mParticleWork(0), mEnableParticleLinearDepth(false), _8c(0xffffffff),
      mGpuParticleHeapSize(0x100000), mEffectModelHeapSize(0x20000),
      mPtclEmitCallbackHeapSize(0x10000), mFileIOCheckout(false), _a0(0), _a8(0),
      mModelWorkHeapUnitCount(0), mModelWorkBufferSize(0x30000),
      mEnableBatchProcessStreamOut(true) {}

SystemTask::CreateArg::~CreateArg() {}

SystemTask::DetailNode::~DetailNode() {
    // The explicit base destruction makes this destructor user-provided, which is what forces the
    // compiler to emit the vtable pointer update the original performs; sead::hostio::Node's
    // destructor itself is trivial, so the call is elided.
    sead::hostio::Node::~Node();
}

// NON_MATCHING: the copy of the create argument is emitted as individual field copies followed by
// a shorter block copy instead of a single block copy over the whole member area, the two sizes of
// the embedded frame buffer are stored separately instead of as one wide store, and the constant
// for the default flags is materialized with a different instruction split. Object state and
// behaviour are identical.
SystemTask::SystemTask(const CreateArg& arg, const sead::TaskConstructArg& task_arg)
    : sead::TaskBase(task_arg, "gsys::SystemTask"), mIsCreated(false), mCreateArg(arg),
      mFlags(0xfff6c900), mStateFlags(0), mCalcFlags(0), mOptionFlags(0), mState(0), mPrevState(0),
      mStateFrameCount(0), mStateTransitionPending(false), mBufferFlags(0),
      mFrameWorkerMgr(nullptr), mController(nullptr), mMCMgr(nullptr), mDebugGridNumU(4),
      mDebugGridNumV(4), mLogicalFrameBuffer(sead::Vector2f(1.0f, 1.0f), 0.0f, 0.0f, 1.0f, 1.0f) {
    mMethodTreeNodes[0].bind(sead::Delegate<SystemTask>(this, &SystemTask::preCalc_),
                             "gsys::SystemTask::PreCalc");
    mMethodTreeNodes[1].bind(sead::Delegate<SystemTask>(this, &SystemTask::postCalc_),
                             "gsys::SystemTask::PostCalc");
    mMethodTreeNodes[2].bind(sead::Delegate<SystemTask>(this, &SystemTask::drawTV_),
                             "gsys::SystemTask::DrawTV");
    mMethodTreeNodes[3].bind(sead::Delegate<SystemTask>(this, &SystemTask::drawDRC_),
                             "gsys::SystemTask::DrawDRC");
    mMethodTreeNodes[4].bind(sead::Delegate<SystemTask>(this, &SystemTask::postDrawTV),
                             "gsys::SystemTask::PostDrawTV");
    mMethodTreeNodes[5].bind(sead::Delegate<SystemTask>(this, &SystemTask::postDrawDRC),
                             "gsys::SystemTask::PostDrawDRC");

    mWorkerMgr = nullptr;
    mIsFirstFrameOfState = false;
    mDisplayLayers[0] = nullptr;
    mDisplayLayers[1] = nullptr;
    mNextDisplayLayers[0] = nullptr;
    mNextDisplayLayers[1] = nullptr;
}

void SystemTask::drawTV_() {
    if ((mStateFlags & cDrawReadyMask) != cDrawReadyMask)
        return;

    ProcessMeter::instance()->measureBeginSystem("Draw(TV)", static_cast<ProcessMeter::Type>(3));
    agl::DrawContext draw_context;

    if (!(mStateFlags & StateFlag_PreDrawDone)) {
        mStateFlags |= StateFlag_PreDrawDone;
        if (ModelMgr::instance()) {
            ProcessMeter::instance()->measureBeginSystem("FFLDraw",
                                                         static_cast<ProcessMeter::Type>(3));
            ModelMgr::instance()->createFFLTexturePerFrame(&draw_context);
            ProcessMeter::instance()->measureEndSystem();
        }
        if ((mFlags & cGPUUpdateMask) == Flag_UpdateGPUAfterFFLDraw)
            updateGPU_();
    }

    agl::driver::NVNMgr::instance()->beginTiledCachingDebug(&draw_context);
    auto* const frame_buffer = invokeDrawTV_(&draw_context);
    agl::driver::NVNMgr::instance()->endTiledCachingDebug(&draw_context);

    if ((mFlags & cGPUUpdateMask) == 0)
        updateGPU_();
    mStateFlags &= ~StateFlag_PreDrawDone;

    if (frame_buffer) {
        frame_buffer->bind(&draw_context);
        sead::Viewport viewport(*frame_buffer);
        viewport.apply(&draw_context, *frame_buffer);
        draw_context.changeShaderMode(agl::cShaderMode_UniformRegister,
                                      static_cast<agl::ShaderOptimizeType>(0));
    }

    ProcessMeter::instance()->measureEndSystem();
}

// NON_MATCHING: the frame slot order differs: the draw context object and the FFL draw string
// temporary are assigned to different positions in the stack frame than in the original (the
// original keeps the draw context at the bottom of the frame), so the frame accesses use
// different offsets. The instructions are otherwise identical.
void SystemTask::drawDRC_() {
    if ((mStateFlags & cDrawReadyMask) != cDrawReadyMask)
        return;

    ProcessMeter::instance()->measureBeginSystem("Draw(DRC)", static_cast<ProcessMeter::Type>(3));
    agl::DrawContext draw_context;
    bool pre_draw_done = false;

    if (!(mStateFlags & StateFlag_PreDrawDone)) {
        mStateFlags |= StateFlag_PreDrawDone;
        if (ModelMgr::instance()) {
            ProcessMeter::instance()->measureBeginSystem("FFLDraw",
                                                         static_cast<ProcessMeter::Type>(3));
            ModelMgr::instance()->createFFLTexturePerFrame(&draw_context);
            ProcessMeter::instance()->measureEndSystem();
        }
        if ((mFlags & cGPUUpdateMask) == Flag_UpdateGPUAfterFFLDraw)
            updateGPU_();
        pre_draw_done = true;
    }

    if (agl::lyr::Renderer::instance()->isDrcEnabled())
        invokeDrawDRC_(&draw_context);

    if (!pre_draw_done) {
        if ((mFlags & cGPUUpdateMask) == 0)
            updateGPU_();
        mStateFlags &= ~StateFlag_PreDrawDone;
    }

    ProcessMeter::instance()->measureEndSystem();
}

void SystemTask::postDrawTV() {
    if ((mStateFlags & cDrawReadyMask) != cDrawReadyMask)
        return;

    ProcessMeter::instance()->measureBeginSystem("PostDraw(TV)",
                                                 static_cast<ProcessMeter::Type>(3));
    if (agl::utl::ScreenShotMgr::instance()) {
        agl::DrawContext draw_context;
        agl::utl::ScreenShotMgr::instance()->captureTV(&draw_context);
    }
    ProcessMeter::instance()->measureEndSystem();
}

void SystemTask::postDrawDRC() {
    if ((mStateFlags & cDrawReadyMask) != cDrawReadyMask)
        return;

    ProcessMeter::instance()->measureBeginSystem("PostDraw(DRC)",
                                                 static_cast<ProcessMeter::Type>(3));
    if (agl::utl::ScreenShotMgr::instance()) {
        agl::DrawContext draw_context;
        agl::utl::ScreenShotMgr::instance()->captureDRC(&draw_context);
    }
    ProcessMeter::instance()->measureEndSystem();
}

// NON_MATCHING: the reset of the singleton is scheduled after the compiler-generated member
// destructors instead of before them, and the empty destructor of the logical frame buffer is
// not inlined away because sead's definition is not visible. Both are code generation differences.
SystemTask::~SystemTask() {
    if (mModelWorkBuffer) {
        operator delete(mModelWorkBuffer);
        mModelWorkBuffer = nullptr;
    }

    if (mIsCreated)
        sInstance = nullptr;
}

void SystemTask::setFrameUpdateScale(f32 scale) {
    mDetailNode.mScale.z = scale;
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The compiler keeps
// mCalcFlags in a different register across the calls, materialises the LOD flag at a different
// point of the screenshot branch and orders the scaled frame buffer size stores, the renderer flag
// update and the render buffer casts differently. Every value, store and branch is identical.
void SystemTask::invokeCalcFrame_() {
    if (ResourceEditor::instance()) {
        ProcessMeter::instance()->measureBeginSystem("ResourceEditor::calc",
                                                     static_cast<ProcessMeter::Type>(6));
        ResourceEditor::instance()->calc(mIsFirstFrameOfState);
        ProcessMeter::instance()->measureEndSystem();
    }

    if (mStateFlags & StateFlag_RequestLayerUpdate)
        agl::fctr::GPUStressChecker::instance()->calc();

    f32 scale_x = mDetailNode.mScale.x;
    f32 scale_y = mDetailNode.mScale.y;
    u32 lod_flag = (mCalcFlags >> 9) & 1;

    auto* const screenshot_mgr = agl::utl::ScreenShotMgr::instance();
    if (screenshot_mgr) {
        screenshot_mgr->calc();
        screenshot_mgr->mGammaCorrect = (mOptionFlags & 1) != 0;

        if (screenshot_mgr->mTvReserved || screenshot_mgr->mDrcReserved) {
            const u32 mode = screenshot_mgr->mMode;
            lod_flag = ((mCalcFlags & 0x200) != 0) || ((mode & ~1u) != 2);
            if (mode < 2) {
                const f32 gamma = screenshot_mgr->mGamma;
                scale_x *= gamma;
                scale_y *= gamma;
                if (gamma < 1.0f)
                    agl::driver::GraphicsDriverMgr::instance()->waitDrawDone();
            }
            if (!(mCalcFlags & 0x100)) {
                ModelViewInfo::forceLodLevel(true, 0);
                mCalcFlags |= 0x10000;
            }
        } else if (mCalcFlags & 0x10000) {
            mCalcFlags &= ~0x10000u;
            ModelViewInfo::forceLodLevel(false, 0);
        }
    }

    const u32 lod_scale = (mCalcFlags & 0x100) ? 0 : 1;
    auto* const renderer = agl::lyr::Renderer::instance();

    const f32 fb0_w = static_cast<f32>(mCreateArg.mFrameBufferSize[0].x) * scale_x;
    const f32 fb0_h = static_cast<f32>(mCreateArg.mFrameBufferSize[0].y) * scale_y;
    const f32 fb1_w = static_cast<f32>(mCreateArg.mFrameBufferSize[1].x) * scale_x;
    const f32 fb1_h = static_cast<f32>(mCreateArg.mFrameBufferSize[1].y) * scale_y;

    agl::lyr::RenderDisplay* display0 = renderer->getRenderDisplay(0);
    display0->mFrameBufferSize.x = fb0_w;
    display0->mFrameBufferSize.y = fb0_h;
    display0->mFlags |= 0x200;
    agl::lyr::RenderDisplay* display1 = renderer->getRenderDisplay(1);
    display1->mFrameBufferSize.x = fb1_w;
    display1->mFrameBufferSize.y = fb1_h;
    display1->mFlags |= 0x200;

    ProcessMeter::instance()->measureBeginSystem("Renderer::calc",
                                                 static_cast<ProcessMeter::Type>(3));
    if (mCalcFlags & 0x2)
        renderer->mFlags |= 0x2;
    else
        renderer->mFlags &= ~0x2u;
    renderer->calc((mStateFlags >> 2) & 1);
    ProcessMeter::instance()->measureEndSystem();

    if (screenshot_mgr) {
        agl::RenderBuffer* const tv_render_buffer =
            sead::DynamicCast<agl::RenderBuffer>(renderer->getRenderDisplay(0)->getRenderBuffer());
        agl::RenderBuffer* const drc_render_buffer =
            sead::DynamicCast<agl::RenderBuffer>(renderer->getRenderDisplay(1)->getRenderBuffer());
        screenshot_mgr->mTvRenderBuffer = tv_render_buffer;
        screenshot_mgr->mDrcRenderBuffer = drc_render_buffer;
    }

    const s32 prev_state = mPrevState;
    ParticleMgr::instance()->preCalc(
        static_cast<ParticleMgr::PauseType>(static_cast<u32>(prev_state) < 3 ? prev_state : 0),
        (mStateFlags >> 3) & 1);

    if (ModelMgr::instance()) {
        u32 flags = 0;
        if (lod_flag & lod_scale)
            flags |= 0x8;
        flags |= (mFlags >> 6) & 0x3;
        flags |= (mFlags >> 3) & 0x4;
        flags |= (mFlags >> 4) & 0x1;
        flags |= (mOptionFlags & 0x1) << 4;
        flags |= mIsFirstFrameOfState << 5;
        flags |= (mStateFlags & 0x4) << 4;
        flags |= (mStateFlags >> 3) & 0x80;
        ModelMgr::instance()->calcFrame(flags, mDetailNode.mScale.z);
    }

    if (agl::utl::DebugPrimitiveMgr::instance()) {
        ProcessMeter::instance()->measureBeginSystem("DebugPrimitiveMgr",
                                                     static_cast<ProcessMeter::Type>(6));
        ProcessMeter::instance()->measureEndSystem();
    }
}

void SystemTask::calcPerf_(const agl::lyr::RenderInfo& info) const {
    agl::DrawContext* const draw_context = info.getDrawContext();

    switch (info.getRenderStep()) {
    case 2:
    case 3:
        if (mStateFlags & StateFlag_RequestLayerUpdate)
            agl::fctr::GPUStressChecker::instance()->end(draw_context);
        break;
    case 0:
        if (mStateFlags & StateFlag_RequestLayerUpdate) {
            agl::GPUCache::invalidateAll(draw_context);
            agl::fctr::GPUStressChecker::instance()->start(draw_context);
        }
        break;
    }
}

// NON_MATCHING: the original keeps the index==0 and index==1 arms as two separate blocks,
// while here the compiler lays them out with an inverted branch. Same instructions otherwise.
void SystemTask::setFrameBufferSize(s32 index, const sead::Vector2i& size) {
    sead::Vector2i* frame_buffer_size = &mCreateArg.mFrameBufferSize[0];
    if (index == 1)
        frame_buffer_size = &mCreateArg.mFrameBufferSize[1];
    else if (index != 0)
        return;

    *frame_buffer_size = size;
}

void SystemTask::exit() {
    LogMgr::deleteInstance();
    ShaderHolder::deleteInstance();
    ModelMgr::deleteInstance();
    ModelResourceMgr::deleteInstance();
    ResourceEditor::deleteInstance();
    ParticleMgr::deleteInstance();
    agl::utl::DebugPrimitiveMgr::deleteInstance();
    agl::lyr::Renderer::deleteInstance();
    agl::Finalize();
}

void SystemTask::__auto0(s32 state) {
    mState = state;
}

void SystemTask::waitDrawDoneCallback(bool wait_done) {
    if (wait_done)
        sInstance->updateGPU_();
}

void SystemTask::createResource(sead::ArchiveRes* resource, sead::ArchiveRes* system_resource,
                                sead::ArchiveRes* app_resource, sead::Heap* heap) {
    agl::LoadResource(resource);
    if (!system_resource)
        return;

    auto* device = new (heap, 8) sead::ArchiveFileDevice(system_resource);
    mArchiveFileDevice = device;

    if (ShaderHolder::instance())
        ShaderHolder::instance()->initialize(system_resource, heap, mCreateArg.mDebugHeap);

    if (!ApplicationPackage::instance())
        return;

    ApplicationPackage::instance()->setSystemModelShader(system_resource);

    if (app_resource) {
        ApplicationPackage::instance()->setApplicationPackage(app_resource, heap,
                                                              mCreateArg.mDebugHeap);
        if (!mCreateArg.mCreateParticleSystem)
            return;

        if (!heap)
            heap = sead::HeapMgr::instance()->getCurrentHeap();
        heap->getFreeSize();
        ParticleMgr::createInstance(heap);

        auto* config = ApplicationPackage::instance()->getParticleConfig();
        ParticleMgr::instance()->initialize(
            mCreateArg.mParticleWork, heap, mCreateArg.mDebugHeap, config->getGpuParticleHeapSize(),
            config->getEffectModelHeapSize(), config->getPtclEmitCallbackHeapSize(),
            config->isParticleLinearDepthEnabled(), config->isBatchProcessStreamOutEnabled());
    } else {
        if (!mCreateArg.mCreateParticleSystem)
            return;

        if (!heap)
            heap = sead::HeapMgr::instance()->getCurrentHeap();
        heap->getFreeSize();
        ParticleMgr::createInstance(heap);

        ParticleMgr::instance()->initialize(
            mCreateArg.mParticleWork, heap, mCreateArg.mDebugHeap, mCreateArg.mGpuParticleHeapSize,
            mCreateArg.mEffectModelHeapSize, mCreateArg.mPtclEmitCallbackHeapSize,
            mCreateArg.mEnableParticleLinearDepth, mCreateArg.mEnableBatchProcessStreamOut);
    }
}

}  // namespace gsys
