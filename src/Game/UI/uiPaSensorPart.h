#pragma once

#include "Game/UI/uiPartBase.h"

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The Sheikah Sensor gauge shown by the main screen's mini map.
/// Not decompiled yet; only the RTTI and the members needed by ScreenMainScreen are declared.
class PaSensorPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaSensorPart(eui::LayoutEx* owner);
    ~PaSensorPart() override;

    void init();
    void update();
    void updateSheikSensorGauge();
    void updateSheikSensorGaugeAnims();
    void updateSheikSensorGaugeSound();
    void updateSensorDirectionAnim();
    void resetAnimatorsIfRequested();
    void onScreenInitBeforeStageGen();
    void onOpenStart() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void playTargetSetAnim();
    void playTargetClearedAnim();
};

}  // namespace uking::ui
