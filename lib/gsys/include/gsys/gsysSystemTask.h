#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <framework/seadMethodTree.h>
#include <framework/seadTaskBase.h>
#include <gfx/seadFrameBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <mc/seadJobQueue.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class ArchiveFileDevice;
class ArchiveRes;
class Controller;
class Heap;
class WorkerMgr;
}  // namespace sead

namespace agl {
class DrawContext;
}

namespace agl::lyr {
class Layer;
class RenderInfo;
}  // namespace agl::lyr

namespace ksys::frm {
class MCMgr;
}

namespace uking::frm {
class RootTask;
}

namespace gsys {

class SystemJob;

/// The task that drives the game's main loop.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with the layout the decompiled callers need.
class SystemTask : public sead::TaskBase, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(SystemTask, sead::TaskBase)

    /// The description used to create the system task. The agl renderer and the various gsys
    /// managers are configured from these settings. A copy of this is kept inside SystemTask.
    struct CreateArg {
        CreateArg();
        virtual ~CreateArg() {}

        s32 _08;                             // 0x08
        sead::Heap* mHeap;                   // 0x10
        sead::Heap* mDebugHeap;              // 0x18
        sead::Vector2i mDisplaySize[2];      // 0x20
        sead::Vector2i mFrameBufferSize[2];  // 0x30
        u64 mWorkHeapSize;                   // 0x40
        u64 mDynamicTextureAllocSize;        // 0x48
        u64 mDynamicTextureHeapSize;         // 0x50
        u64 mDynamicUniformBlockHeapSize;    // 0x58
        u64 mModelHeapSize;                  // 0x60
        u64 _68;                             // 0x68
        u64 mMinBlockSize;                   // 0x70
        bool mCreateModelSystem;             // 0x78
        bool mCreateParticleSystem;          // 0x79
        bool mEnableGammaCorrect;            // 0x7a
        bool mCreateScreenShotSystem;        // 0x7b
        bool _7c;                            // 0x7c
        bool mEnableDebugHeap;               // 0x7d
        void* mParticleWork;                 // 0x80
        bool mEnableParticleLinearDepth;     // 0x88
        u32 _8c;                             // 0x8c
        u32 mGpuParticleHeapSize;            // 0x90
        u32 mEffectModelHeapSize;            // 0x94
        u32 mPtclEmitCallbackHeapSize;       // 0x98
        bool mFileIOCheckout;                // 0x9c
        u64 _a0;                             // 0xa0
        u64 _a8;                             // 0xa8
        u32 mModelWorkHeapUnitCount;         // 0xb0
        u32 mModelWorkBufferSize;            // 0xb4
        u32 _b8;                             // 0xb8 (not initialized by the constructor)
        bool mEnableBatchProcessStreamOut;   // 0xbc
    };
    static_assert(sizeof(CreateArg) == 0xc0, "CreateArg size mismatch");

    /// A single node of the system task's debug/loading detail tree.
    class DetailNode : public sead::hostio::Node {
    public:
        virtual ~DetailNode();

        sead::Vector3f mScale{1.0f, 1.0f, 1.0f};  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(DetailNode, 0x18);

public:
    /// Flags of mFlags.
    enum Flag : u32 {
        /// The framework's wait-draw-done callback drives updateGPU_(), so the draw steps do not
        /// have to update the GPU themselves.
        Flag_WaitDrawDoneCallback = 1 << 1,
        /// The per-frame calculation is dispatched to the frame worker manager.
        Flag_UseWorkerMgrForFrameCalc = 1 << 2,
        /// The GPU is updated right after the FFL textures were drawn, before the layers.
        Flag_UpdateGPUAfterFFLDraw = 1 << 3,
        /// The model calculation manager is driven from updateGPU_().
        Flag_EnableMCMgrForGPU = 1 << 8,
        /// Together with Flag_UseWorkerMgrForFrameCalc, the frame worker manager also updates the
        /// GPU.
        Flag_UseWorkerMgrForUpdateGPU = 1 << 19,
    };

    /// Flags of mCalcFlags.
    enum CalcFlag : u32 {
        /// The frame buffer is not handed over to the game framework for the TV display.
        CalcFlag_DisableFrameBufferOutput = 1 << 11,
        /// The bounds of the TV display's frame buffer are drawn.
        CalcFlag_DrawFrameBufferBounds = 1 << 13,
        /// The TV display's sizes and scales are drawn as text.
        CalcFlag_DrawDisplayInfo = 1 << 14,
        /// The model calculation manager is not driven from updateGPU_().
        CalcFlag_DisableMCMgrForGPU = 1 << 17,
        /// The debug grid is drawn on the TV display.
        CalcFlag_DrawGrid = 1 << 18,
    };

    /// Flags of mOptionFlags.
    enum OptionFlag : u32 {
        /// The display is rendered with sRGB color instead of linear color.
        OptionFlag_SRGB = 1 << 0,
    };

    /// Flags of mStateFlags.
    enum StateFlag : u32 {
        /// preCalc_() finished.
        StateFlag_PreCalcDone = 1 << 0,
        /// postCalc_() finished.
        StateFlag_PostCalcDone = 1 << 1,
        /// The display layers must be recalculated.
        StateFlag_RequestLayerUpdate = 1 << 2,
        /// The layer display masks are being recalculated.
        StateFlag_UpdateLayerDisplayMask = 1 << 4,
        /// The display layer update was applied.
        StateFlag_LayerUpdateApplied = 1 << 5,
        /// The frame's own pre-draw work (FFL textures and the GPU update) was already done.
        StateFlag_PreDrawDone = 1 << 7,
    };

    /// The bits of mStateFlags that must be set before the frame may be drawn.
    static constexpr u32 cDrawReadyMask = StateFlag_PreCalcDone | StateFlag_PostCalcDone;

public:
    static SystemTask* instance() { return sInstance; }
    static void setInstance(SystemTask* instance);

    void setMCMgr(ksys::frm::MCMgr* mgr) { mMCMgr = mgr; }
    void setFrameWorkerMgr(sead::WorkerMgr* mgr) { mFrameWorkerMgr = mgr; }
    void setController(sead::Controller* controller) { mController = controller; }

    SystemTask(const CreateArg& arg, const sead::TaskConstructArg& task_arg);
    ~SystemTask() override;

    void prepare() override;
    void exit() override;

    void pauseCalc(bool pause) override;
    void pauseDraw(bool pause) override;
    void pauseCalcRec(bool pause) override;
    void pauseDrawRec(bool pause) override;

    void attachCalcImpl() override;
    void attachDrawImpl() override;
    void detachCalcImpl() override;
    void detachDrawImpl() override;

    const sead::RuntimeTypeInfo::Interface* getCorrespondingMethodTreeMgrTypeInfo() const override;
    sead::MethodTreeNode* getMethodTreeNode(s32 method_type) override;

    /// Runs the resource editor, the renderer and the scene managers.
    void invokeCalcFrame_();
    /// Waits for the GPU to finish the work that was submitted for this frame.
    void updateGPU_();
    /// Draws the TV display and returns the frame buffer that was drawn into.
    sead::FrameBuffer* invokeDrawTV_(agl::DrawContext* draw_context);
    /// Draws the DRC display.
    void invokeDrawDRC_(agl::DrawContext* draw_context);

    void createResource(sead::ArchiveRes* resource, sead::ArchiveRes* system_resource,
                        sead::ArchiveRes* app_resource, sead::Heap* heap);

    void setFrameUpdateScale(f32 scale);
    void setFrameBufferSize(s32 index, const sead::Vector2i& size);

    /// Sets the state the system task transitions to.
    void __auto0(s32 state);

    /// Called by the framework once it has waited for the drawing to finish.
    static void waitDrawDoneCallback(bool wait_done);

    void searchAglShaderFile(void** file, void** size,
                             const sead::SafeStringBase<char>& name) const;

private:
    friend class uking::frm::RootTask;

    /// Dummy callback that is registered with the framework together with
    /// waitDrawDoneCallback().
    static void nullCallback_() {}

    /// Calls the model-graph manager for the given step if it was hooked in and enabled.
    void invokeMCMgr_(s32 step);

    /// The per-frame calculation steps.
    void preCalc_();
    void postCalc_();
    void drawTV_();
    void drawDRC_();
    void postDrawTV();
    void postDrawDRC();

    /// The step the frame calculation job runs.
    void calcFrame_();
    /// The perf callback that is registered with the renderer.
    void calcPerf_(const agl::lyr::RenderInfo& info) const;

    bool mIsCreated;                                            // 0xd8
    sead::SafeArray<sead::MethodTreeNode, 6> mMethodTreeNodes;  // 0xe0

    /// The layers that are switched to when the state becomes 1.
    agl::lyr::Layer* mNextDisplayLayers[2];  // 0x470
    /// The layers that are currently assigned to the TV and DRC displays.
    agl::lyr::Layer* mDisplayLayers[2];  // 0x480

    CreateArg mCreateArg;  // 0x490

public:
    /// System flags; see Flag. The game sets flags on the system task, so this is public.
    u32 mFlags;  // 0x550

private:
    u32 mStateFlags;                              // 0x554
    u32 mCalcFlags;                               // 0x558
    u32 mOptionFlags;                             // 0x55c
    sead::ArchiveFileDevice* mArchiveFileDevice;  // 0x560
    s32 mState;                                   // 0x568
    s32 mPrevState;                               // 0x56c
    /// The number of frames the current state has been active for.
    s32 mStateFrameCount;  // 0x570
    /// Set together with mState; the frame freeze is applied on the next transition.
    bool mStateTransitionPending;      // 0x574
    u8 _575[3];                        // 0x575
    u32 mBufferFlags;                  // 0x578
    sead::WorkerMgr* mFrameWorkerMgr;  // 0x580
    sead::Controller* mController;     // 0x588
    ksys::frm::MCMgr* mMCMgr;          // 0x590
    /// The worker manager that the current step is dispatched to.
    sead::WorkerMgr* mWorkerMgr;  // 0x598
    /// Whether the frame that is being processed is the first one of the state.
    bool mIsFirstFrameOfState;  // 0x5a0
    DetailNode mDetailNode;     // 0x5a8
    /// The buffer that ModelWorkBuffer::initialize() was handed; owned by the task.
    void* mModelWorkBuffer = nullptr;        // 0x5c0
    sead::FixedSizeJQ mCalcFrameJobQueue;    // 0x5c8
    sead::Buffer<SystemJob> mCalcFrameJobs;  // 0x668
    /// The number of grid cells the debug grid is drawn with.
    u8 mDebugGridNumU;  // 0x678
    u8 mDebugGridNumV;  // 0x679
    u8 _67a[6];         // 0x67a
    /// The frame buffer that the system task itself renders into.
    sead::LogicalFrameBuffer mLogicalFrameBuffer;  // 0x680
    u8 _6a0[8];                                    // 0x6a0

    static SystemTask* sInstance;
};
KSYS_CHECK_SIZE_NX150(SystemTask, 0x6a8);

}  // namespace gsys
