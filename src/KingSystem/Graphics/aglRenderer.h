#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadFrameBuffer.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <mc/seadJobQueue.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "common/aglTextureEnum.h"
#include "lyr/aglRenderDLBuffer.h"
#include "lyr/aglRenderDisplay.h"

namespace sead {
class Controller;
class Heap;
}  // namespace sead

namespace agl {
class DrawContext;
}

namespace gsys {
class SystemTask;
}

namespace agl::lyr {

class DrawMethod;
class Layer;
class LayerJob;
class RenderDisplay;

/// The rendering manager.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the layout and interface the decompiled callers need.
class Renderer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Renderer)
    friend class gsys::SystemTask;

public:
    /// The stages a callback draw method can be registered for.
    enum CallbackType {
        /// Invoked before the TV display is drawn.
        cCallbackType_BeginDraw = 0,
        /// Invoked before the DRC display is drawn.
        cCallbackType_BeginDrawDRC = 1,
        /// Invoked after the TV display was drawn.
        cCallbackType_EndDraw = 2,
        /// Invoked after the DRC display was drawn.
        cCallbackType_EndDrawDRC = 3,
        /// Invoked after a display list was pushed back on either display.
        cCallbackType_PushBackDL = 4,
    };

    /// The state of the debug camera.
    enum DebugCameraState {
        /// The debug camera is disabled.
        cDebugCameraState_Disabled = 0,
        /// The debug camera is active and follows the controller input.
        cDebugCameraState_Active = 1,
        /// The debug camera is active but does not follow the controller input.
        cDebugCameraState_Fixed = 2,
    };

    Renderer() {
        _468 = 0;
        mJobIndexSecondQueueMax = 0;
        mJobIndexThirdQueueMax = 0;
    }
    virtual ~Renderer();

    /// Returns the layer at `index`, or the first layer if `index` is out of range.
    Layer* getLayer(u32 index) const {
        const u32 size = static_cast<u32>(mLayers.size());
        Layer* const* layers = mLayers.getBufferPtr();
        if (index < size)
            return layers[index];
        return layers[0];
    }

    /// Returns the render display at `index`, or the first display if `index` is out of range.
    RenderDisplay* getRenderDisplay(s32 index) const {
        const u32 size = static_cast<u32>(mRenderDisplays.size());
        RenderDisplay* const* displays = mRenderDisplays.getBufferPtr();
        if (u32(index) < size)
            return displays[index];
        return displays[0];
    }

    bool removeLayer(Layer* layer);

    /// Registers a callback draw method that is invoked at the given rendering stage.
    void setCallback(CallbackType type, DrawMethod* method);

    /// Removes every draw method that was created from `object` from all layers.
    void removeDrawMethodByObject(const void* object);

    /// Changes the state of the debug camera and updates all layers accordingly.
    void changeDebugCameraState(DebugCameraState state);

    /// Returns the current state of the debug camera.
    DebugCameraState getDebugCameraState() const {
        return static_cast<DebugCameraState>(mDebugCameraState);
    }

    /// Assigns a newly created layer to this renderer before it is used.
    void initLayer_(Layer* layer, s32 index, const sead::SafeStringBase<char>& name,
                    s32 displayType, sead::Heap* heap);

    /// Arguments used to create the renderer.
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        void setDisplayInfo(s32 index, const sead::Vector2i& size, const sead::Vector2i& position);

    private:
        friend class Renderer;

        sead::Vector2i mDisplaySize[2];              // 0x08
        sead::Vector2i mDisplayPosition[2];          // 0x18
        s32 mNumDisplays;                            // 0x28
        s32 mNumLayers;                              // 0x2c
        u32 mNumDisplayListsPerLayer;                // 0x30
        u64 mDLBufferSize;                           // 0x38
        u64 mDLBufferSize2;                          // 0x40
        u32 mDLBufferCount;                          // 0x48
        u32 mFlags;                                  // 0x4c
        u32 mMultiSampleType;                        // 0x50
        sead::LogicalFrameBuffer* mFrameBuffers[2];  // 0x58
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x68);

    void initialize(const CreateArg& arg, sead::Heap* heap1, sead::Heap* heap2);

    /// Recalculates the layers and the render displays.
    /// `layer_update_requested` is set when the layers were requested to be recalculated this
    /// frame; together with the renderer flags it decides whether the render display list buffer
    /// is cleared.
    void calc(bool layer_update_requested);
    /// Builds the display lists of the displays selected by `display_mask` (one bit per display).
    /// With `use_worker_mgr`, the layer jobs are collected, sorted and enqueued in the job queues
    /// so that the worker manager runs them; otherwise they are invoked directly on this thread.
    void calcCommand(bool use_worker_mgr, u32 display_mask);

    /// Whether the DRC (Wii U gamepad) display is rendered.
    bool isDrcEnabled() const { return (mFlags & 0x8) != 0; }

    /// Whether the render display at `index` has the render buffer that it is scanned out to.
    bool hasRenderBuffer(s32 index) const { return (getRenderDisplay(index)->mFlags & 0x400) != 0; }

    void postCalcCommand();
    /// Builds the display lists of all displays on this thread. Skipped when a worker manager is
    /// used, because the job queues that were pushed to it do that work.
    void calcGPU(bool use_worker_mgr) const;
    bool draw(agl::DrawContext* drawContext, s32 index) const;

public:
    u32 mMultiSampleType = 0;                      // 0x28
    u8 _2c[0x30 - 0x2c];                           // 0x2c: padding before mRenderDisplays
    sead::Buffer<RenderDisplay*> mRenderDisplays;  // 0x30
    sead::Buffer<Layer*> mLayers;                  // 0x40
    sead::Buffer<LayerJob> mLayerJobs;             // 0x50
    sead::Buffer<LayerJob> mSubLayerJobs;          // 0x60
    sead::Buffer<LayerJob> mGpuLayerJobs;          // 0x70

    RenderDLBuffer mRenderDLBuffer;  // 0x80

    TextureFormat mColorFormat = static_cast<TextureFormat>(29);    // 0x1b0
    TextureFormat mDepthFormat = static_cast<TextureFormat>(0x3c);  // 0x1b4
    mutable u32 mFlags = 0xc2c;                                     // 0x1b8
    u8 mState = 0;                                                  // 0x1bc
    /// Set while the debug camera toggle input is being tracked.
    u8 mDebugCameraToggleFlag = 0;  // 0x1bd
    /// The number of display lists that a layer may store; passed to RenderDisplay::initialize.
    u8 mDisplayListNumPerLayer = 0;  // 0x1be
    u8 _1bf[0x1c0 - 0x1bf];          // 0x1bf: padding before mCallbacks
    /// The callbacks that are registered with the renderer; see setCallback().
    DrawMethod* mCallbacks[5];        // 0x1c0
    sead::FixedSizeJQ mJobQueues[4];  // 0x1e8
    s32 _468;                         // 0x468: never read
    /// The highest layer job index that goes into the second job queue; a higher index goes into
    /// the first queue.
    s32 mJobIndexSecondQueueMax;  // 0x46c
    /// The highest layer job index that goes into the third job queue; a higher index goes into
    /// one of the other two queues.
    s32 mJobIndexThirdQueueMax;               // 0x470
    u8 _474[0x478 - 0x474];                   // 0x474: padding before mCriticalSection
    sead::CriticalSection mCriticalSection;   // 0x478
    s32 mDebugCameraState = 0;                // 0x4b8
    s32 mDebugCameraToggleTimer = 0;          // 0x4bc
    sead::Controller* mController = nullptr;  // 0x4c0
    f32 _4c8 = 1.0f;                          // 0x4c8: never read
    u32 _4cc = 0;                             // 0x4cc: never read
    u32 _4d0 = 0;                             // 0x4d0: never read
    f32 _4d4 = 0.9f;                          // 0x4d4: never read
    u8 mDisplayMode = 0;                      // 0x4d8
    u8 mDebugCameraToggled = 0;               // 0x4d9
    u8 mFrameCount = 0;                       // 0x4da
    /// The number of frames between two calcCommand/calcGPU/draw calls.
    u8 mCalcInterval = 1;  // 0x4db
    /// The job granularity that is set on every job queue.
    u8 mJobGranularity = 1;  // 0x4dc
    /// The color target index that the frame buffers are allocated with.
    u8 mColorTargetIndex = 0;  // 0x4dd
    /// The depth target index that the frame buffers are allocated with.
    u8 mDepthTargetIndex = 1;  // 0x4de
    u8 _4df[0x4f0 - 0x4df];    // 0x4df: tail padding

private:
    friend class Layer;

    void lockLayerList_();
    void unlockLayerList_();
};
KSYS_CHECK_SIZE_NX150(Renderer, 0x4f0);

}  // namespace agl::lyr
