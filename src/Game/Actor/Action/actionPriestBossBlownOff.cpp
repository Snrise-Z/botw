#include "Game/Actor/Action/actionPriestBossBlownOff.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

PriestBossBlownOff::PriestBossBlownOff(const InitArg& arg) : BlownOff(arg) {
    mIsDownXLinkEmitted = false;
}

PriestBossBlownOff::~PriestBossBlownOff() = default;

s32 PriestBossBlownOff::getBlowOffDamageKind(uking::act::DamageManagerBase* damage_mgr) {
    if (!uking::act::isBgGroundHit(mActor, false) && damage_mgr->getReactionType() == 8)
        return 12;

    return damage_mgr->getReactionType();
}

void PriestBossBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    BlownOff::enter_(params);

    mIsDownXLinkEmitted = false;

    if (auto* cc = mActor->getCharacterController())
        cc->setContactAll();
}

void PriestBossBlownOff::leave_() {
    BlownOff::leave_();

    if (auto* cc = mActor->getCharacterController())
        cc->setContactNone();
}

void PriestBossBlownOff::loadParams_() {
    BlownOff::loadParams_();
}

// The boss has to be lying down for the effect to play, so the check is done against the up
// axis of its matrix.
void PriestBossBlownOff::calc_() {
    BlownOff::calc_();

    if (mIsDownXLinkEmitted)
        return;

    if (mActor->getMtx().m[1][1] < 0.70710677f && isOnGetUpGround()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "Down", ksys::xlink::SearchType::Both, nullptr);
        mIsDownXLinkEmitted = true;
    }
}

}  // namespace uking::action
