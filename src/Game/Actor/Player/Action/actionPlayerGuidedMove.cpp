#include "Game/Actor/Player/Action/actionPlayerGuidedMove.h"

namespace uking::action {

PlayerGuidedMove::PlayerGuidedMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuidedMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

// Guided movement finishes through finishGuidedMove rather than PlayerAction's leave hook.
void PlayerGuidedMove::leave_() {}

bool PlayerGuidedMove::isChangeable() const {
    return false;
}

void PlayerGuidedMove::loadParams_() {
    getStaticParam(&mDecSpdDist_s, "DecSpdDist");
    getDynamicParam(&mStickValue_d, "StickValue");
    getStaticParam(&mForceTurnDist_s, "ForceTurnDist");
}

bool PlayerGuidedMove::getTargetPos(sead::Vector3f* pos) {
    return false;
}

void PlayerGuidedMove::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
