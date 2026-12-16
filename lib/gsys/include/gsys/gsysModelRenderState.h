#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <gfx/seadGraphics.h>
#include <gfx/seadGraphicsContext.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelEnum.h"

namespace gsys {

class G3dResMaterialEx;
class IModelResourceCallback;

/// A mirror of the fields of sead::GraphicsContext that the model render state writes.
///
/// The decompiled sead header keeps most of GraphicsContext's members private and only exposes a
/// handful of setters, so the state is written through this layout-compatible view.
struct GraphicsContextFields {
    struct BlendTarget {
        sead::Graphics::BlendFactor sourceColorFactor;       // 0x00
        sead::Graphics::BlendFactor sourceAlphaFactor;       // 0x01
        sead::Graphics::BlendFactor destinationColorFactor;  // 0x02
        sead::Graphics::BlendFactor destinationAlphaFactor;  // 0x03
        sead::Graphics::BlendEquation colorEquation;         // 0x04
        sead::Graphics::BlendEquation alphaEquation;         // 0x05
    };

    bool mDepthTestEnable;                     // 0x00
    bool mDepthWriteEnable;                    // 0x01
    bool mAlphaTestEnable;                     // 0x02
    bool mStencilTestEnable;                   // 0x03
    u32 mBlendEnableMask;                      // 0x04
    sead::Color4f mBlendColor;                 // 0x08
    f32 mAlphaTestRefValue;                    // 0x18
    u32 mColorMask;                            // 0x1c
    u32 mStencilRef;                           // 0x20
    u32 mStencilValueMask;                     // 0x24
    BlendTarget mBlendTargets[8];              // 0x28
    f32 mPolygonOffsetFactor;                  // 0x58
    f32 mPolygonOffsetUnits;                   // 0x5c
    f32 mPolygonOffsetClamp;                   // 0x60
    sead::Graphics::DepthFunc mDepthFunc;      // 0x64
    sead::Graphics::CullingMode mCullingMode;  // 0x65
    sead::Graphics::AlphaFunc mAlphaTestFunc;  // 0x66
    u8 _67[0x11];                              // 0x67
};
static_assert(sizeof(GraphicsContextFields) >= 0x78);

/// The render state of a material, built from the render information stored in its .bfres file.
class ModelRenderState {
public:
    ModelRenderState();
    virtual ~ModelRenderState();

    /// Reads every render info parameter of \a material and fills in the render state.
    void update(G3dResMaterialEx* material, IModelResourceCallback* callback);

private:
    /// The render state mode the material is drawn with. The values 3 and 4 are the ones a
    /// material gets when its pass is overridden.
    enum class Mode : u8 {
        Opaque = 0,
        Mask = 1,
        Translucent = 2,
        TranslucentSeal = 3,
        TranslucentXlu = 4,
        Custom = 5,
    };

    /// The faces a material is drawn for. Note that this is a different ordering from
    /// ModelEnum::DisplayFaceType, which only names the render info values.
    enum class FaceType : u8 {
        Back = 0,
        Front = 1,
        Both = 2,
        None = 3,
    };

    /// The mode the material is drawn with, after its pass override was applied.
    Mode mMode;  // 0x08
    /// The render state mode the material was configured with.
    Mode mRenderStateMode;  // 0x09
    u8 mDisplayFace;        // 0x0a
    u8 mPriorityHintType;   // 0x0b
    u8 mPriority;           // 0x0c
    u8 mPassType;           // 0x0d
    u8 _0e[0x10 - 0x0e];    // 0x0e
    /// The bits of the render info booleans that are enabled for the material.
    u32 mRenderInfoBoolFlags;                // 0x10
    sead::GraphicsContext mGraphicsContext;  // 0x14
};
KSYS_CHECK_SIZE_NX150(ModelRenderState, 0x90);

}  // namespace gsys
