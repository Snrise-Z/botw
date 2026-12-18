#include <gsys/gsysSystemTask.h>

#include <common/aglDrawContext.h>
#include <driver/aglNVNMgr.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysModelMgr.h>
#include <gsys/gsysProcessMeter.h>
#include <prim/seadDelegate.h>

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
      mFrameBufferSize{sead::Vector2i(1280, 720), sead::Vector2i(854, 480)}, _40(0x800000),
      _48(0x4000000), _50(0x2000000), _58(0x100000), _60(0x400000), _68(0x200000), _70(0x10000),
      _78(true), _79(true), _7a(false), _7b(false), _7c(true), _7d(true), _80(0), _88(false),
      _8c(0xffffffff), _90(0x100000), _94(0x20000), _98(0x10000), _9c(false), _a0(0), _a8(0),
      _b0(0), _b4(0x30000), _bc(true) {}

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

}  // namespace gsys
