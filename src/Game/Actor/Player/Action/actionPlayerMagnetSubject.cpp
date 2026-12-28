#include "Game/Actor/Player/Action/actionPlayerMagnetSubject.h"
#include "Game/MagneMgr.h"

namespace uking::action {

PlayerMagnetSubject::PlayerMagnetSubject(const InitArg& arg) : PlayerAction(arg) {}

bool PlayerMagnetSubject::isFailed() const {
    auto* mgr = MagneMgr::instance();
    if (mgr && mgr->isMagneGrabCancelRequested())
        return true;
    return false;
}

bool PlayerMagnetSubject::isChangeable() const {
    return false;
}

void PlayerMagnetSubject::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerMagnetSubject::leave_() {
    PlayerAction::leave_();
}

void PlayerMagnetSubject::loadParams_() {
    getStaticParam(&mDRCEnergy_s, "DRCEnergy");
}

void PlayerMagnetSubject::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
