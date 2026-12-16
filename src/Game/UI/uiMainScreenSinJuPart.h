#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// One of the four Divine Beast "hero soul" icons shown on the main screen.
/// Not decompiled yet; only the RTTI and the members needed by other screens are declared.
class MainScreenSinJuPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenSinJuPart(eui::LayoutEx* owner);
    ~MainScreenSinJuPart() override;

    void init();
    void update();
    void setHeroSoulType(s32 type);
    void updateCountAndGauge();
    void updateStateFromPlayerInfo();
    bool checkCharged();
    void emitGiftChargedSoundMaybe();
    s32 getUseCountFromPlayer();
};

}  // namespace uking::ui
