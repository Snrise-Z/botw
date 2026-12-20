#include "Game/Actor/Action/actionNPCEndHorseReception.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCEndHorseReception::NPCEndHorseReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCEndHorseReception::~NPCEndHorseReception() = default;

bool NPCEndHorseReception::oneShot_() {
    if (!uking::ui::isShopHorseScreenOpen())
        return false;

    uking::ui::closeShopHorseScreen();
    return true;
}

}  // namespace uking::action
