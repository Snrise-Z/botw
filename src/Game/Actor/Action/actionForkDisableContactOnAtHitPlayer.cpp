#include "Game/Actor/Action/actionForkDisableContactOnAtHitPlayer.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

ForkDisableContactOnAtHitPlayer::ForkDisableContactOnAtHitPlayer(const InitArg& arg)
    : ForkDisableContact(arg) {}

ForkDisableContactOnAtHitPlayer::~ForkDisableContactOnAtHitPlayer() = default;

bool ForkDisableContactOnAtHitPlayer::init_(sead::Heap* heap) {
    return ForkDisableContact::init_(heap);
}

void ForkDisableContactOnAtHitPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkDisableContact::enter_(params);
}

void ForkDisableContactOnAtHitPlayer::leave_() {
    ForkDisableContact::leave_();
}

void ForkDisableContactOnAtHitPlayer::loadParams_() {
    ForkDisableContact::loadParams_();
}

void ForkDisableContactOnAtHitPlayer::calc_() {
    ForkDisableContact::calc_();
}

bool ForkDisableContactOnAtHitPlayer::shouldEnableContacts() const {
    if (!uking::act::hasAttackInfo(mActor))
        return false;

    const s32 num_infos = uking::act::getNumAttackInfo(mActor);
    for (s32 i = 0; i < num_infos; ++i) {
        auto* info = uking::act::getAttackInfo(mActor, i);
        if (info && ksys::act::isPlayerProfile(&info->mProcLink))
            return true;
    }
    return false;
}

bool ForkDisableContactOnAtHitPlayer::shouldKeepContactsEnabled() const {
    return uking::ai::checkASAttackEventActive(mActor, nullptr, 0, 0);
}

}  // namespace uking::action
