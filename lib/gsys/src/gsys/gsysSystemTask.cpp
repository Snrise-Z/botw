#include <gsys/gsysSystemTask.h>

#include <common/aglDrawContext.h>
#include <common/aglGPUCache.h>
#include <common/aglInitialize.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <driver/aglNVNMgr.h>
#include <fctr/aglGPUStressChecker.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <framework/nx/seadGameFrameworkNx.h>
#include <framework/seadMethodTreeMgr.h>
#include <framework/seadSingleScreenMethodTreeMgr.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysApplicationPackage.h>
#include <gsys/gsysDebugCtrl.h>
#include <gsys/gsysLogMgr.h>
#include <gsys/gsysModelMgr.h>
#include <gsys/gsysModelResource.h>
#include <gsys/gsysModelSharedResource.h>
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
#include <mc/seadWorkerMgr.h>
#include <prim/seadDelegate.h>
#include <prim/seadScopedLock.h>
#include <resource/seadArchiveRes.h>
#include <utility/aglDebugPrimitiveMgr.h>
#include <utility/aglDevTools.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglScreenShotMgr.h>

#include "KingSystem/Framework/frmMCMgr.h"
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
      mDynamicTextureHeapSize(0x2000000), mDynamicUniformBlockHeapSize(0x100000),
      mModelHeapSize(0x400000), _68(0x200000), mMinBlockSize(0x10000), mCreateModelSystem(true),
      mCreateParticleSystem(true), mEnableGammaCorrect(false), mCreateScreenShotSystem(false),
      _7c(true), mEnableDebugHeap(true), mParticleWork(0), mEnableParticleLinearDepth(false),
      _8c(0xffffffff), mGpuParticleHeapSize(0x100000), mEffectModelHeapSize(0x20000),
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

void SystemTask::attachCalcImpl() {}

void SystemTask::attachDrawImpl() {
    sead::MethodTreeMgr* mgr = getMethodTreeMgr();
    sead::ScopedLock<sead::CriticalSection> lock(&mgr->mCS);

    attachMethodWithCheck(3, &mMethodTreeNodes[2]);

    sead::Framework* framework = getFramework();
    sead::MethodTreeMgr* method_tree_mgr = framework->getMethodTreeMgr();
    if (sead::IsDerivedFrom<sead::SingleScreenMethodTreeMgr>(method_tree_mgr))
        method_tree_mgr->getRootMethodTreeNode(2)->pushBackChild(&mMethodTreeNodes[4]);
}

void SystemTask::detachCalcImpl() {
    mMethodTreeNodes[0].detachAll();
    mMethodTreeNodes[1].detachAll();
}

void SystemTask::detachDrawImpl() {
    mMethodTreeNodes[2].detachAll();
    mMethodTreeNodes[3].detachAll();
    mMethodTreeNodes[4].detachAll();
    mMethodTreeNodes[5].detachAll();
}

void SystemTask::pauseCalc(bool pause) {
    const auto flag = pause ? sead::MethodTreeNode::cPause_Self : sead::MethodTreeNode::cPause_None;
    mMethodTreeNodes[0].setPauseFlag(flag);
    mMethodTreeNodes[1].setPauseFlag(flag);
}

void SystemTask::pauseDraw(bool pause) {
    const auto flag = pause ? sead::MethodTreeNode::cPause_Self : sead::MethodTreeNode::cPause_None;
    mMethodTreeNodes[2].setPauseFlag(flag);
    mMethodTreeNodes[3].setPauseFlag(flag);
    mMethodTreeNodes[4].setPauseFlag(flag);
    mMethodTreeNodes[5].setPauseFlag(flag);
}

void SystemTask::pauseCalcRec(bool pause) {
    const auto flag = pause ? sead::MethodTreeNode::cPause_Both : sead::MethodTreeNode::cPause_None;
    mMethodTreeNodes[0].setPauseFlag(flag);
    mMethodTreeNodes[1].setPauseFlag(flag);
}

void SystemTask::pauseDrawRec(bool pause) {
    const auto flag = pause ? sead::MethodTreeNode::cPause_Both : sead::MethodTreeNode::cPause_None;
    mMethodTreeNodes[2].setPauseFlag(flag);
    mMethodTreeNodes[3].setPauseFlag(flag);
    mMethodTreeNodes[4].setPauseFlag(flag);
    mMethodTreeNodes[5].setPauseFlag(flag);
}

const sead::RuntimeTypeInfo::Interface* SystemTask::getCorrespondingMethodTreeMgrTypeInfo() const {
    return sead::MethodTreeMgr::getRuntimeTypeInfoStatic();
}

sead::MethodTreeNode* SystemTask::getMethodTreeNode(s32 method_type) {
    switch (method_type) {
    case 0:
        return &mMethodTreeNodes[0];
    case 1:
        return &mMethodTreeNodes[1];
    case 2:
    case 3:
    case 4:
        return &mMethodTreeNodes[2];
    default:
        return nullptr;
    }
}

void SystemTask::searchAglShaderFile(void** file, void** size,
                                     const sead::SafeStringBase<char>& name) const {
    ApplicationPackage::instance()->searchAglShaderFile(file, size, name);
}

void SystemTask::invokeMCMgr_(s32 step) {
    if ((mFlags & Flag_EnableMCMgrForGPU) && mMCMgr && !(mCalcFlags & CalcFlag_DisableMCMgrForGPU))
        mMCMgr->calcFromGsysSystemTask(step, &mWorkerMgr);
}

// NON_MATCHING: register allocation and instruction scheduling only. The same MCMgr steps, the
// same renderer and model-manager calls and the same worker job queue are used, but the compiler
// keeps the worker manager address and the core mask values in different registers, which also
// makes the stack frame eight bytes smaller.
void SystemTask::updateGPU_() {
    if ((mFlags & (Flag_UseWorkerMgrForFrameCalc | Flag_UseWorkerMgrForUpdateGPU)) ==
        (Flag_UseWorkerMgrForFrameCalc | Flag_UseWorkerMgrForUpdateGPU))
        mWorkerMgr = mFrameWorkerMgr;
    else
        mWorkerMgr = nullptr;

    ProcessMeter::instance()->measureBeginSystem("UpdateGPU", static_cast<ProcessMeter::Type>(3));

    invokeMCMgr_(12);

    agl::lyr::Renderer* renderer = agl::lyr::Renderer::instance();
    renderer->calcGPU(mWorkerMgr != nullptr);

    if (mWorkerMgr) {
        sead::JobQueue* queue = &renderer->mJobQueues[3];
        if (queue->getNumJobs() != 0)
            mWorkerMgr->pushJobQueue(
                "RenderDisplay::calcGPU", queue,
                sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
                sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
    }

    if (ModelMgr::instance())
        ModelMgr::instance()->calcGPU(mWorkerMgr);

    if (ParticleMgr::instance())
        ParticleMgr::instance()->getNnVfxSystem()->FlushTempBuffer();

    invokeMCMgr_(13);

    if (mWorkerMgr) {
        mWorkerMgr->run();
        mWorkerMgr->sync();
    }

    ProcessMeter::instance()->measureEndSystem();
}

void SystemTask::invokeDrawDRC_(agl::DrawContext* draw_context) {
    ProcessMeter::instance()->measureBeginSystem("Draw(invokeDrawDRC)",
                                                 static_cast<ProcessMeter::Type>(3));

    agl::lyr::Renderer::instance()->draw(draw_context, 1);

    if (agl::lyr::Renderer::instance()->hasRenderBuffer(1)) {
        // The game framework has to be a GameFrameworkNx to expose the current frame buffer; the
        // cast itself is only the runtime type check.
        sead::DynamicCast<sead::GameFrameworkNx>(getFramework());
    }

    ProcessMeter::instance()->measureEndSystem();
}

}  // namespace gsys
