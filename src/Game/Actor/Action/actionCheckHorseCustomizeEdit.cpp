#include "Game/Actor/Action/actionCheckHorseCustomizeEdit.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

CheckHorseCustomizeEdit::CheckHorseCustomizeEdit(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CheckHorseCustomizeEdit::~CheckHorseCustomizeEdit() = default;

bool CheckHorseCustomizeEdit::oneShot_() {
    uking::ui::checkHorseCustomizeEdit();
    return true;
}

}  // namespace uking::action
