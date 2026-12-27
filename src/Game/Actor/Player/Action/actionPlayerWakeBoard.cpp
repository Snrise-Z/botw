#include "Game/Actor/Player/Action/actionPlayerWakeBoard.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

PlayerWakeBoard::PlayerWakeBoard(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWakeBoard::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerWakeBoard::leave_() {
    PlayerAction::leave_();
}

void PlayerWakeBoard::loadParams_() {}

bool PlayerWakeBoard::handleMessage_(const ksys::Message& message) {
    switch (message.getType().value) {
    case 0x08000025:  // Wake board crash
    case 0x08000026:  // Towing release
        mDismountRequested = true;
        return true;
    default:
        return false;
    }
}

bool PlayerWakeBoard::isChangeable() const {
    return false;
}

void PlayerWakeBoard::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
