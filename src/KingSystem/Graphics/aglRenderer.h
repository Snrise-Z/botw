#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadFrameBuffer.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <mc/seadJobQueue.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "lyr/aglRenderDLBuffer.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::lyr {

class Layer;

/// The rendering manager.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the layout and interface the decompiled callers need.
class Renderer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Renderer)
public:
    Renderer() {
        mField468 = 0;
        mField470 = 0;
    }
    virtual ~Renderer();

    /// Returns the layer at `index`, or the first layer if `index` is out of range.
    Layer* getLayer(u32 index) const {
        if (index < mNumLayers)
            return mLayers[index];
        return mLayers[0];
    }

    /// Returns the layer at `index` that is rendered into a separate frame buffer, or the first
    /// such layer if `index` is out of range.
    Layer* getRenderLayer(u32 index) const {
        return mRenderLayers[index < mNumRenderLayers ? index : 0];
    }

    bool removeLayer(Layer* layer);

    /// Arguments used to create the renderer.
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        void setDisplayInfo(s32 index, const sead::Vector2i& size, const sead::Vector2i& position);

    private:
        sead::Vector2i mDisplaySize[2];              // 0x08
        sead::Vector2i mDisplayPosition[2];          // 0x18
        s32 mNumDisplays;                            // 0x28
        s32 mNumLayers;                              // 0x2c
        u32 mField030;                               // 0x30
        u64 mDLBufferSize;                           // 0x38
        u64 mDLBufferSize2;                          // 0x40
        u32 mDLBufferCount;                          // 0x48
        u32 mFlags;                                  // 0x4c
        u32 mField050;                               // 0x50
        sead::LogicalFrameBuffer* mFrameBuffers[2];  // 0x58
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x68);

    void initialize(const CreateArg& arg, sead::Heap* heap1, sead::Heap* heap2);
    bool draw(agl::DrawContext* drawContext, s32 index) const;

private:
    u32 mField028 = 0;                // 0x28
    u8 _2c[0x4];                      // 0x2c
    u32 mNumRenderLayers = 0;         // 0x30
    u8 _34[0x4];                      // 0x34
    Layer** mRenderLayers = nullptr;  // 0x38
    u32 mNumLayers = 0;               // 0x40
    u8 _44[0x4];                      // 0x44
    Layer** mLayers = nullptr;        // 0x48
    u32 mNumLayerJobs = 0;            // 0x50
    u8 _54[0x4];                      // 0x54
    void* mLayerJobs = nullptr;       // 0x58
    u32 mNumSubLayerJobs = 0;         // 0x60
    u8 _64[0x4];                      // 0x64
    void* mSubLayerJobs = nullptr;    // 0x68
    u32 mNumGpuLayerJobs = 0;         // 0x70
    u8 _74[0x4];                      // 0x74
    void* mGpuLayerJobs = nullptr;    // 0x78

    RenderDLBuffer mRenderDLBuffer;  // 0x80

    s32 mField1b0 = 29;                      // 0x1b0
    s32 mField1b4 = 0x3c;                    // 0x1b4
    u32 mField1b8 = 0xc2c;                   // 0x1b8
    u16 mField1bc = 0;                       // 0x1bc
    u8 mField1be = 0;                        // 0x1be
    u8 _1bf[0x1e8 - 0x1bf];                  // 0x1bf
    sead::FixedSizeJQ mJobQueue0;            // 0x1e8
    sead::FixedSizeJQ mJobQueue1;            // 0x288
    sead::FixedSizeJQ mJobQueue2;            // 0x328
    sead::FixedSizeJQ mJobQueue3;            // 0x3c8
    u64 mField468;                           // 0x468
    u32 mField470;                           // 0x470
    u8 _474[0x478 - 0x474];                  // 0x474
    sead::CriticalSection mCriticalSection;  // 0x478
    u64 mField4b8 = 0;                       // 0x4b8
    u64 mField4c0 = 0;                       // 0x4c0
    f32 mField4c8 = 1.0f;                    // 0x4c8
    u32 mField4cc = 0;                       // 0x4cc
    u32 mField4d0 = 0;                       // 0x4d0
    f32 mField4d4 = 0.9f;                    // 0x4d4
    u16 mField4d8 = 0;                       // 0x4d8
    u8 mField4da = 0;                        // 0x4da
    bool mField4db = true;                   // 0x4db
    bool mField4dc = true;                   // 0x4dc
    bool mField4dd = false;                  // 0x4dd
    bool mField4de = true;                   // 0x4de
    u8 _4df[0x4f0 - 0x4df];                  // 0x4df
};
KSYS_CHECK_SIZE_NX150(Renderer, 0x4f0);

}  // namespace agl::lyr
