#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d skeletal animation resource's data block. Only the fields used by gsys
/// are declared; the name is stored as a two-byte-length-prefixed string.
struct ResSkeletalAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x30];                    // 0x18
    u8 mFlags;                       // 0x48
    u8 _49[0x7];                     // 0x49
    s32 mFrameCount;                 // 0x50
    u8 _54[0x4];                     // 0x54
    u16 mBoneCount;                  // 0x58
    u8 _5a[0x6];                     // 0x5a
};
KSYS_CHECK_SIZE_NX150(ResSkeletalAnimData, 0x60);

}  // namespace nn::g3d
