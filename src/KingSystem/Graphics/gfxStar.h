#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <detail/aglUniformBlock.h>
#include <hostio/seadHostIONode.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace agl {
class ShaderProgram;
}  // namespace agl

namespace ksys::gfx {

/// The star field that is drawn in the night sky with the "star_render" shader program.
class Star : public sead::hostio::Node {
public:
    Star();
    ~Star();

    /// A single star of the field. The stars are uploaded to the GPU in batches through the
    /// "UnitInfo" uniform block.
    struct Unit {
        sead::Vector3f mDirection;  // 0x00 unit vector
        f32 mRandom0;               // 0x0c random in [0, 1)
        f32 mRandom1;               // 0x10 random in [range_min, range_max)
        f32 mRandom2;               // 0x14 random in [range_min, range_max)
        f32 mRandom3;               // 0x18 random in [range_min, range_max)
        f32 mRandom4;               // 0x1c random in [0, 1)
    };
    static_assert(sizeof(Unit) == 0x20);

private:
    /// Releases the star's buffers and uniform blocks.
    void clear();

    /// A "Context" uniform block (the parameters shared by every star) with the data that is
    /// attached to it.
    struct ContextBlock {
        u64 _0;                    // 0x00 (not touched by the decompiled code)
        agl::UniformBlock mBlock;  // 0x08
    };
    static_assert(sizeof(ContextBlock) == 0x80);

    /// The "star_render" shader program(s).
    sead::Buffer<agl::ShaderProgram*> mShaderPrograms;  // 0x08

    /// Unit vector around which the star field is oriented.
    sead::Vector3f mDirection;  // 0x18
    /// Angle of the star field's rotation, in radians.
    f32 mAngle;  // 0x24
    /// Distance at which the stars are placed from the star field's position.
    f32 mDistance;  // 0x28
    /// Range of the stars' size.
    f32 mStarSizeMin;  // 0x2c
    f32 mStarSizeMax;  // 0x30
    f32 _34;           // 0x34 (fed to the Context uniform)
    /// Linear remapping applied to the star field's elevation (scale and bias).
    f32 mElevationScale;  // 0x38
    f32 mElevationBias;   // 0x3c
    f32 _40;              // 0x40 (fed to the Context uniform)
    /// Rotation applied to the star field.
    sead::Quatf mRotation;  // 0x44
    /// Position the star field is drawn at.
    sead::Vector3f mPosition;  // 0x54

    /// Number of stars in a single "UnitInfo" block.
    u32 mUnitsPerBlock;  // 0x60
    u32 _64;             // 0x64 (not touched by the decompiled code)

    /// The stars of the field.
    sead::Buffer<Unit> mUnits;  // 0x68

    /// The view the star field's uniform blocks are uploaded for.
    u8 mViewIndex;  // 0x78

    /// The "UnitInfo" uniform blocks that hold the stars.
    sead::Buffer<agl::UniformBlock> mUnitBlocks;  // 0x80
    /// The "Context" uniform blocks.
    sead::Buffer<ContextBlock> mContextBlocks;  // 0x90

    /// Bit 0 is set while the star's buffers and uniform blocks have been allocated.
    u32 mFlags;  // 0xa0
};
KSYS_CHECK_SIZE_NX150(Star, 0xa8);

}  // namespace ksys::gfx
