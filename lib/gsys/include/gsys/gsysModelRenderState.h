#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadGraphicsContext.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysGraphicsContextFields.h"

namespace gsys {

class G3dResMaterialEx;
class IModelResourceCallback;

/// The render state of a material, built from the render information stored in its .bfres file.
class ModelRenderState {
public:
    ModelRenderState();
    virtual ~ModelRenderState();

    /// Reads every render info parameter of \a material and fills in the render state.
    void update(G3dResMaterialEx* material, IModelResourceCallback* callback);

    /// The bits of the render info booleans that are enabled for the material.
    u32 getRenderInfoBoolFlags() const { return mRenderInfoBoolFlags; }
    /// The pass the material belongs to.
    u8 getPassType() const { return mPassType; }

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

    /// The mode the material is drawn with, after its pass override was applied. The mode is stored
    /// in the low three bits of the field.
    Mode getMode() const { return static_cast<Mode>(static_cast<u8>(mMode) & 0x7); }

private:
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
