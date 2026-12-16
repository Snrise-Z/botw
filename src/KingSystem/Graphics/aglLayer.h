#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadCamera.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {
class CopyLayerTexture;
}  // namespace gsys

namespace agl::lyr {

class DrawMethod;

/// A rendering layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer {
public:
    Layer() = default;
    virtual ~Layer();

    SEAD_RTTI_BASE(Layer)

    DrawMethod* pushBackDrawMethod(u32 render_step, DrawMethod* method);
    DrawMethod* pushBackDrawMethod(DrawMethod* method);

    void setEnable(bool enable);

    sead::Camera* getRenderCamera() const;
    sead::Projection* getRenderProjection() const;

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

    // 0x08: not decompiled yet.
    u8 _8[0x8];  // 0x08
    /// The frame buffer that this layer is rendered into.
    sead::LogicalFrameBuffer* mFrameBuffer;  // 0x10
    // 0x18: not decompiled yet.
    u8 _18[0x18];  // 0x18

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
    u8 mField099;     // 0x99
    u8 mField09a;     // 0x9a

    /// Set to 3 for layers that show debug information.
    u8 mRenderStep = 0;  // 0x9b

    /// The display order of this layer.
    s32 mOrder;  // 0x9c

    // 0xa0: not decompiled yet.
    u8 _a0[0x200 - 0xa0];

    DebugInfo* mDebugInfo;  // 0x200

    // 0x208: not decompiled yet.
    u8 _208[0x230 - 0x208];  // 0x208

    /// A pointer checked before the layer's shader context is cleared.
    void* mField230;  // 0x230

    // 0x238: not decompiled yet.
    u8 _238[0x3e8 - 0x238];  // 0x238

    /// The copy layer texture that is currently attached to this layer, if any.
    gsys::CopyLayerTexture* mCopyLayerTexture;  // 0x3e8

    // 0x3f0: not decompiled yet.
    u8 _3f0[0xa00 - 0x3f0];

    /// The bounds that this layer is rendered into.
    sead::BoundBox2f* mScreenArea = nullptr;  // 0xa00

    // 0xa08: not decompiled yet.
    u8 _a08[0xc44 - 0xa08];  // 0xa08

    /// Rendering flags; bit 5 is checked before clearing the shader context.
    u8 mField0c44;  // 0xc44

    // 0xc45: not decompiled yet.
    u8 _c45[0xe88 - 0xc45];
};
KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace agl::lyr
