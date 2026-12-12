#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"

namespace uking::ui {

/// The parsed item icon resource stores its texture info at 0x38. The resource class itself has
/// not been decompiled yet, so only the layout is described here.
class PickUpWinIconResource {
public:
    u8 _0[0x38];
    nn::ui2d::TextureInfo mTextureInfo;  // 0x38
};

}  // namespace uking::ui
