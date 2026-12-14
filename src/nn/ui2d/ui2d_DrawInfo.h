/**
 * @file DrawInfo.h
 * @brief Per-screen draw information.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {

/// Base draw information that a layout is calculated and drawn with.
class DrawInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    DrawInfo();
    virtual ~DrawInfo();

    u8 _8[0xf8 - 0x08];  // 0x08
};
KSYS_CHECK_SIZE_NX150(DrawInfo, 0xf8);

}  // namespace nn::ui2d
