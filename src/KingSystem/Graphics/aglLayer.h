#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadCamera.h>
#include <gfx/seadColor.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/gsysLayerTexture.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Controller;
class Heap;
}  // namespace sead

namespace agl {
class TextureData;
}

namespace agl::utl {
class MultiFilter;
}

namespace gsys {
class CopyLayerTexture;
}  // namespace gsys

namespace agl::lyr {

class DrawMethod;
class LayerJob;
class RenderInfo;
class Renderer;

/// A rendering layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer : public sead::IDisposer, public sead::hostio::Node {
public:
    Layer();
    virtual ~Layer();

    SEAD_RTTI_BASE(Layer)

    virtual s32 getRenderStepNum() const = 0;
    virtual sead::SafeString getRenderStepName(s32 index) const = 0;

    virtual void initializeImpl(sead::Heap* heap) {}
    virtual void calcImpl() {}
    virtual void postCalcCommandImpl() {}
    virtual void preDrawImpl(const RenderInfo& info) const {}
    virtual void preDrawRenderStepImpl(const RenderInfo& info) const {}
    virtual void preDrawRenderStepMethodImpl(const RenderInfo& info,
                                             const DrawMethod& method) const {}
    virtual void postDrawRenderStepMethodImpl(const RenderInfo& info,
                                              const DrawMethod& method) const {}
    virtual void postDrawRenderStepImpl(const RenderInfo& info) const {}
    virtual void postDrawImpl(const RenderInfo& info) const {}
    virtual bool isRenderStepGPUCalc(s32 index) const { return false; }
    virtual bool isRenderStepNoDependency(s32 index) const { return false; }
    virtual bool isForceInvisible() const { return false; }
    virtual bool isForceDisableClear() const { return false; }
    virtual void calcJobWeight() {}

    DrawMethod* pushBackDrawMethod(u32 render_step, DrawMethod* method);
    DrawMethod* pushBackDrawMethod(DrawMethod* method);

    void setEnable(bool enable);

    /// Sets the position that the debug camera bound to this layer is placed at.
    void setBoundDebugCameraAt(const sead::Vector3f& pos);

    /// Whether the layer is enabled; see setEnable().
    bool isEnabled() const { return (mFlags & 1) != 0; }

    void calc_(const sead::Controller* controller, s32 debugCameraTimer, bool flag);
    void postCalcCommand_();
    bool isRenderingEnabled() const;

    /// Clears the frame buffer that this layer renders into, if it has one of its own.
    void clearColor_(const RenderInfo& info) const;
    /// Draws the render step that \a info describes.
    void drawRenderStep_(const RenderInfo& info) const;
    /// Draws the debug information that \a info describes.
    void drawDebugInfo_(const RenderInfo& info) const;
    /// Records the size of a display list of this layer; the largest size is kept.
    void setLastDisplayListSize(u64 size) const;

    void removeDrawMethodByObject(const void* object);

    void setDisplayType(s32 displayType);
    void initialize_(sead::Heap* heap);

    void copyCurrentCameraToDebugCamera_();
    void copyCurrentProjectionToDebugProjection_();

    sead::Camera* getRenderCamera() const;
    sead::Projection* getRenderProjection() const;

    /// The camera substituted when a layer does not have a render camera of its own.
    static sead::LookAtCamera sDefaultCamera;

    /// A debug camera and the parameters that it can be adjusted with.
    class DebugInfo {
    public:
        DebugInfo();

    private:
        s32 mTimer;                                // 0x000
        sead::LookAtCamera mCamera;                // 0x008
        sead::LookAtCamera mCameraBackup;          // 0x068
        f32 mAtDistance;                           // 0x0c8
        f32 mRotate;                               // 0x0cc
        sead::Vector3f mCameraOffset;              // 0x0d0
        u64 mField0e0;                             // 0x0e0 (left uninitialized)
        f32 mPitch;                                // 0x0e8
        f32 mRoll;                                 // 0x0ec
        f32 mFovY;                                 // 0x0f0
        f32 mFovX;                                 // 0x0f4
        f32 mField0f8;                             // 0x0f8
        f32 mAspect;                               // 0x0fc
        sead::Projection* mProjection;             // 0x100
        sead::PerspectiveProjection mPerspective;  // 0x108
        sead::DirectProjection mDirect;            // 0x1c8
        sead::OrthoProjection mOrtho;              // 0x2c0
        u64 mField370;                             // 0x370
        f32 mField378;                             // 0x378
        f32 mField37c;                             // 0x37c
        f32 mScale0380;                            // 0x380
        f32 mScale0384;                            // 0x384
        u32 mField388;                             // 0x388
        f32 mField38c[2];                          // 0x38c
        f32 mScale0394;                            // 0x394
        u64 mField398;                             // 0x398
        u32 mField3a0;                             // 0x3a0
        u64 mField3a8;                             // 0x3a8
        u32 mField3b0;                             // 0x3b0
        f32 mField3b4[2];                          // 0x3b4
        u32 mField3bc;                             // 0x3bc
        f32 mScale03c0;                            // 0x3c0
        u32 mField3c4;                             // 0x3c4
        sead::FixedSafeString<256> mText;          // 0x3c8
    };
    KSYS_CHECK_SIZE_NX150(DebugInfo, 0x4e0);

    /// The renderer that owns this layer.
    Renderer* mRenderer;  // 0x28

    /// The viewport that this layer is rendered into.
    sead::Viewport mViewport;  // 0x30

    /// The viewport that this layer's render steps are drawn into.
    sead::Viewport mRenderViewport;  // 0x58

    sead::Camera* mRenderCamera;          // 0x80
    sead::Projection* mRenderProjection;  // 0x88

    u16 mFlags;       // 0x90
    u16 mFlags2;      // 0x92
    u16 mFlags3;      // 0x94
    u8 mField096;     // 0x96
    u8 mField097;     // 0x97
    u8 mDisplayType;  // 0x98
    /// Overrides the display type that this layer is assigned to; 0xff means unset.
    u8 mForcedDisplayType;  // 0x99
    /// The displays that this layer was pushed to during the last calc.
    u8 mDisplayMask;  // 0x9a

    /// Set to 3 for layers that show debug information.
    u8 mRenderStep = 0;  // 0x9b

    /// The display order of this layer.
    s32 mOrder;  // 0x9c

    /// The weight of this layer's rendering job.
    s32 mJobWeight;  // 0xa0

    /// The colour the render buffer of the layer is cleared with.
    sead::Color4f mClearColor;  // 0xa4
    /// The depth the render buffer of the layer is cleared with.
    f32 mClearDepth;  // 0xb4

    // 0xb8: not decompiled yet.
    u8 _b8[0xc8 - 0xb8];  // 0xb8

    /// The largest display list size that was observed for this layer.
    mutable u32 mLastDisplayListSize;  // 0xc8
    u8 _cc[0xd0 - 0xcc];               // 0xcc

    /// The job that builds this layer's display list.
    LayerJob* mDrawJob;  // 0xd0
    /// The job that builds this layer's sub-display list.
    LayerJob* mSubDrawJob;  // 0xd8
    /// The job that calculates this layer's GPU work.
    LayerJob* mGpuCalcJob;  // 0xe0

    /// The name of this layer.
    sead::FixedSafeString<256> mName;  // 0xe8

    DebugInfo* mDebugInfo;  // 0x200

    /// Whether the layer renders into its own texture.
    s32 mHasOwnTexture;  // 0x208

    // 0x20c: not decompiled yet.
    u8 _20c[4];  // 0x20c

    /// The filter applied to the layer's texture.
    agl::utl::MultiFilter* mMultiFilter;  // 0x210

    // 0x218: not decompiled yet.
    void* mField218;  // 0x218

    /// The layer whose texture this layer displays, if any.
    Layer* mTextureSourceLayer;  // 0x220

    /// The texture coordinate passed to the layer's texture filters.
    sead::Vector2f mFilterTexCoord;  // 0x228

    /// A texture that is drawn on top of the layer.
    agl::TextureData* mOverlayTexture;  // 0x230

    /// The sampler for mOverlayTexture.
    agl::TextureSampler mOverlayTextureSampler;  // 0x238

    // 0x3a8: not decompiled yet.
    u8 _3a8[8];  // 0x3a8

    /// The name used when the layer is registered with the debug texture page.
    sead::FixedSafeString<32> mDebugName;  // 0x3b0

    /// The copy layer texture that is currently attached to this layer, if any.
    gsys::CopyLayerTexture* mCopyLayerTexture;  // 0x3e8

    /// The layer texture that this layer renders into.
    gsys::LayerTexture mLayerTexture;  // 0x3f0

    /// The render buffer that draws into the layer texture.
    agl::RenderBuffer mRenderBuffer;  // 0x8e8

    union {
        /// The render target color that the layer renders into.
        agl::RenderTargetColor mRenderTargetColor;  // 0x950

        struct {
            u8 _950[0xa00 - 0x950];
            /// The bounds that the layer is rendered into. In the original binary this field
            /// overlaps the render target color's texture data.
            sead::BoundBox2f* mScreenArea;  // 0xa00
            u8 _a08[0xac8 - 0xa08];
        };
    };

    /// The texture that holds the layer's rendered frame, if any.
    agl::TextureData* mDynamicTexture;  // 0xac8

    /// The sampler for mDynamicTexture.
    agl::TextureSampler mDynamicTextureSampler;  // 0xad0

    /// The texture allocator use size that was observed when the layer was last drawn.
    s32 mLastTextureUseSize;  // 0xc40

    /// Rendering flags; bit 1 forces the layer to be invisible and bit 5 is checked before
    /// clearing the shader context.
    u16 mRenderFlags;  // 0xc44

    // 0xc46: not decompiled yet.
    u8 _c46[0xc48 - 0xc46];  // 0xc46

    /// The debug texture page that the layer's texture is registered with.
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0xc48
};
KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace agl::lyr
