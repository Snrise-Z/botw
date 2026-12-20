#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
class ResMaterial;
}  // namespace nn::ui2d

namespace eui {

/// Layout of the nn::ui2d::Material members that the decompiled picture code writes. The
/// NintendoWare header does not expose the material's colours or texture maps, so they are
/// described here.
class PictureMaterial {
public:
    u8 _0[8];                             // 0x00
    sead::Color4u8 mColor1;               // 0x08
    sead::Color4u8 mColor2;               // 0x0c
    u32 mTextureCounts;                   // 0x10
    u32 mTexMapCounts;                    // 0x14
    nn::ui2d::TexMap* mTexMap;            // 0x18
    u64 _20;                              // 0x20
    nn::ui2d::ResMaterial* mResMaterial;  // 0x28
};
KSYS_CHECK_SIZE_NX150(PictureMaterial, 0x30);

}  // namespace eui
