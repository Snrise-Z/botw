#pragma once

#include "Game/UI/uiPartBase.h"

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The scope/camera pointer part of the main screen (the Sheikah Slate scope overlay).
/// Not decompiled yet; only the RTTI and the members needed by other screens are declared.
class MainScreenScopePart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenScopePart(eui::LayoutEx* owner);
    ~MainScreenScopePart() override;

    void init();
    void update();
    void updateTargetPos();
    void updateMapMarkerIconAnims();
    void updateMapMarkerEffects();
    void onOpenStart() override;
    void onCloseStart() override;
    void onScreenInitBeforeStageGen();
    void applyButtonGuide();
    void setButtonGuide();
};

}  // namespace uking::ui
