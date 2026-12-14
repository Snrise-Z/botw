#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace eui {

/// The texture coordinate pattern of a UI material; mTexCoordIndex selects the texture coordinate
/// array that the pattern samples.
class MultiFilterTexPattern {
public:
    u8 _0;              // 0x00
    s8 mTexCoordIndex;  // 0x01
    u8 _2[0xe];         // 0x02
};
KSYS_CHECK_SIZE_NX150(MultiFilterTexPattern, 0x10);

}  // namespace eui
