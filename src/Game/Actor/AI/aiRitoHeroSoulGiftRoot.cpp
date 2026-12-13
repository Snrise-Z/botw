#include "Game/Actor/AI/aiRitoHeroSoulGiftRoot.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/ResidentActorMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

RitoHeroSoulGiftRoot::RitoHeroSoulGiftRoot(const InitArg& arg) : HeroSoulGiftRoot(arg) {}

RitoHeroSoulGiftRoot::~RitoHeroSoulGiftRoot() {
    mBaseProcLink.reset();
}

bool RitoHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return HeroSoulGiftRoot::init_(heap);
}

void RitoHeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mBaseProcLink.hasProc()) {
        if (auto* mgr = ResidentActorMgr::instance()) {
            if (auto* actor = mgr->getActorByName(mActorName_s.cstr()))
                mBaseProcLink.acquire(actor, false);
        }
    }

    mPositionSet = false;
    setPosition();
    HeroSoulGiftRoot::enter_(params);
}

void RitoHeroSoulGiftRoot::setPosition() {
    if (mPositionSet)
        return;
    if (!mBaseProcLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mBaseProcLink, &accessor)) {
        if (accessor.isStateSleep()) {
            accessor.setProperties(getActor()->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
            mPositionSet = true;
        } else if (accessor.isStateCalc()) {
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }
}

void RitoHeroSoulGiftRoot::changeToExit() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mBaseProcLink, &accessor))
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    HeroSoulGiftRoot::changeToExit();
}

// NON_MATCHING: codegen only; the compiler places both temporary strings and the accessor
// in a single stack slot, so the frame is 16 bytes smaller than the original's.
void RitoHeroSoulGiftRoot::calc_() {
    if (!isCurrentChild("退場"))
        setPosition();

    HeroSoulGiftRoot::calc_();

    if (isCurrentChild("待機")) {
        bool is_super_jumping;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            act::PlayerInfo::getPlayerMaybe(&accessor);
            is_super_jumping = act::PlayerBase::isSuperJumping(accessor);
        }

        if (!is_super_jumping)
            HeroSoulGiftRoot::sleepOrChangeToExit();
    }
}

bool RitoHeroSoulGiftRoot::canActivate() {
    bool is_super_jumping;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_super_jumping = act::PlayerBase::isSuperJumping(accessor);
    }

    if (!is_super_jumping)
        return false;

    bool is_in_air;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_in_air = act::PlayerBase::isInAirMaybe(accessor);
    }
    return is_in_air;
}

void RitoHeroSoulGiftRoot::leave_() {
    HeroSoulGiftRoot::leave_();
}

void RitoHeroSoulGiftRoot::loadParams_() {
    HeroSoulGiftRoot::loadParams_();
    getStaticParam(&mActorName_s, "ActorName");
    getStaticParam(&mScale_s, "Scale");
}

}  // namespace uking::ai
