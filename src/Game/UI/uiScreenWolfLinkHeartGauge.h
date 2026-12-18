#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiHeartGauge.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// The Wolf Link heart gauge shown on the HUD while Wolf Link is in the player's party.
class ScreenWolfLinkHeartGauge : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenWolfLinkHeartGauge, ScreenEx)

public:
    ScreenWolfLinkHeartGauge();
    ~ScreenWolfLinkHeartGauge() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;

    const char* getLayoutName_() const override;
    bool isPlayPartsInOut_() const override;

    /// Sets the gauge to the player's current and maximum heart count without animating.
    void refreshHearts();
    /// Stops the heart-up sound that the gauge may be playing.
    void stopHeartUpSound();

private:
    /// The heart gauge created by initializeImpl.
    HeartGauge* mHeartGauge = nullptr;  // 0x3610
};
KSYS_CHECK_SIZE_NX150(ScreenWolfLinkHeartGauge, 0x3618);

}  // namespace uking::ui
