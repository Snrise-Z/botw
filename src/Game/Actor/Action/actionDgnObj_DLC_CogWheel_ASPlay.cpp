#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_ASPlay.h"

#include "Game/GearMgr.h"

namespace uking::action {

DgnObj_DLC_CogWheel_ASPlay::DgnObj_DLC_CogWheel_ASPlay(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DgnObj_DLC_CogWheel_ASPlay::~DgnObj_DLC_CogWheel_ASPlay() = default;

bool DgnObj_DLC_CogWheel_ASPlay::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DgnObj_DLC_CogWheel_ASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    mShouldPlayDirectionAS = true;
}

void DgnObj_DLC_CogWheel_ASPlay::leave_() {
    ksys::act::ai::Action::leave_();
}

void DgnObj_DLC_CogWheel_ASPlay::loadParams_() {}

void DgnObj_DLC_CogWheel_ASPlay::calc_() {
    auto* mgr = GearMgr::instance();
    if (!mgr)
        return;

    if (!mgr->requestUpdate())
        return;

    playGearDirectionAS();
    mShouldPlayDirectionAS = false;
}

void DgnObj_DLC_CogWheel_ASPlay::playGearDirectionAS() {
    auto* mgr = GearMgr::instance();
    if (!mgr)
        return;

    if ((mgr->getGlobalFlags() & 1) == 0 && !mShouldPlayDirectionAS)
        return;

    if (mgr->getRequestFlags(mgr->getRequestedDirection() ^ 1) & 1)
        playAS("Left", false, 0, 0, -1.0f);
    else
        playAS("Right", false, 0, 0, -1.0f);
}

}  // namespace uking::action
