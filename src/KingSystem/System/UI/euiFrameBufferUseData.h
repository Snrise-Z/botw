#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace eui {

/// The payload of a pane's "FrameBufferUse" extra user data: the index of the texture map that
/// the capture is applied to, followed by the extra size of the capture.
struct FrameBufferUseData {
    s32 mMaterialIndex;  // 0x00
    s32 mExtraSizeX;     // 0x04
    s32 mExtraSizeY;     // 0x08
};
KSYS_CHECK_SIZE_NX150(FrameBufferUseData, 0x0c);

}  // namespace eui
