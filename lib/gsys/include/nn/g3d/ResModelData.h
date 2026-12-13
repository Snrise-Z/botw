#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d model resource's data block. Only the fields used by gsys are declared;
/// the name is stored as a two-byte-length-prefixed string.
struct ResModelData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x58];
};
KSYS_CHECK_SIZE_NX150(ResModelData, 0x70);

}  // namespace nn::g3d
