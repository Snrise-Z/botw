#include "Game/Actor/Player/Action/actionPlayerUnbindSheikPad.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerUnbindSheikPad::PlayerUnbindSheikPad(const InitArg& arg) : PlayerAction(arg) {}

PlayerUnbindSheikPad::~PlayerUnbindSheikPad() = default;

bool PlayerUnbindSheikPad::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUnbindSheikPad::loadParams_() {}

bool PlayerUnbindSheikPad::oneShot_() {
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags &= ~0x8000;
    return true;
}

}  // namespace uking::action
