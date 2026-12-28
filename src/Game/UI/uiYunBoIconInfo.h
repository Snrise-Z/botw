#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Position and stop/go state for one of MapMarkerYunBo's two slots.
struct YunBoIconInfo {
    s32 mIndex = 0;
    s32 mStopGoState = 0;
    sead::Vector3f mPosition;
};
KSYS_CHECK_SIZE_NX150(YunBoIconInfo, 0x14);

void setYunboIconInfo(const YunBoIconInfo& info);
void setYunboIconVisible(bool visible);

}  // namespace uking::ui
