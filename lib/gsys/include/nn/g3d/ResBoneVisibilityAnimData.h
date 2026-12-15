#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d bone visibility animation resource's data block. Only the fields used by
/// gsys are declared; the name is stored as a two-byte-length-prefixed string.
struct ResBoneVisibilityAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x40];                    // 0x18
    u8 mFlags;                       // 0x58
    u8 _59[0x7];                     // 0x59
    u16 mBoneCount;                  // 0x60
    u16 mFrameCount;                 // 0x62
    u8 _64[0x4];                     // 0x64
};
KSYS_CHECK_SIZE_NX150(ResBoneVisibilityAnimData, 0x68);

}  // namespace nn::g3d
