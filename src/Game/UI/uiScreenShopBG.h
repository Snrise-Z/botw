#pragma once

#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The background screen of the horse shop. Not decompiled yet; declared here so that the other
/// shop screens can access it.
class ScreenShopBG : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopBG, ScreenEx)

public:
    ScreenShopBG();
    ~ScreenShopBG() override;
};
KSYS_CHECK_SIZE_NX150(ScreenShopBG, 0x3610);

}  // namespace uking::ui
