#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResAnimCurve;

/// Partial model of the animation data of a single material of a g3d material animation resource.
/// Only the fields used by gsys are declared; the remaining ones are unnamed.
class ResPerMaterialAnim {
public:
    /// The animation of one texture slot of the material. The slot shows the texture pattern the
    /// curve evaluates to, or a constant pattern when it is not animated.
    struct TexturePatternAnim {
        u8 _00[0x8];  // 0x00
        /// The index of the curve that evaluates to the texture pattern index, or 0xffff if the
        /// texture slot is not animated.
        u16 mCurveIndex;  // 0x08
        /// The index of the constant texture pattern, used when mCurveIndex is 0xffff.
        u16 mConstantIndex;  // 0x0a
        u8 _0c[0x4];         // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(TexturePatternAnim, 0x10);

    /// A constant texture pattern index of the material.
    struct TexturePatternConstant {
        u8 _00[0x4];        // 0x00
        s32 mPatternIndex;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(TexturePatternConstant, 0x8);

    u8 _00[0x10];  // 0x00
    /// The texture pattern animations of the material.
    TexturePatternAnim* mTexturePatternAnims;  // 0x10
    /// The curves the animations of the material evaluate.
    ResAnimCurve* mCurves;  // 0x18
    /// The constant texture patterns of the material.
    TexturePatternConstant* mTexturePatternConstants;  // 0x20
    u8 _28[0xc];                                       // 0x28
    u16 mTextureCount;                                 // 0x34
    u8 _36[0xa];                                       // 0x36
};
KSYS_CHECK_SIZE_NX150(ResPerMaterialAnim, 0x40);

}  // namespace nn::g3d
