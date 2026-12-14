#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"

namespace eui {
class LetterAnimControl;
}  // namespace eui

namespace ksys::ui {
class Control;
}  // namespace ksys::ui

namespace uking::ui {

/// Displays the equipment stats of the item received in the "get item" window.
class MessageGetGearPart : public PartBase {
public:
    void setRecoverGaugeControlMaybe(ksys::ui::Control* control);
    void setParamVisibleMaybe(bool visible);
    void setEquipAnimMaybe(bool equip);

private:
    /// The control that prints the item's name and description.
    eui::LetterAnimControl* mCaptionControl = nullptr;  // 0x148
};

}  // namespace uking::ui
