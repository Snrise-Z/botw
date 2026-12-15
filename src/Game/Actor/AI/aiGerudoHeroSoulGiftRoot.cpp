#include "Game/Actor/AI/aiGerudoHeroSoulGiftRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actLastBossMgr.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
// Sent by Player::emitKagoLightning when the player is about to perform the attack the hero soul
// reacts to.
constexpr u32 cKagoLightningMessageType = 0x08000028;
// AS trigger event that marks the attack the hero soul reacts to.
constexpr s32 cActivateEventId = 71;
// Radius within which the lightning stun of the gift is effective.
constexpr f32 cStunRadius = 100.0f;
}  // namespace

GerudoHeroSoulGiftRoot::GerudoHeroSoulGiftRoot(const InitArg& arg)
    : HeroSoulGiftRoot(arg), mGiftSender(&getActor()->getMessageTransceiver()),
      mStunSender(*getActor()) {}

GerudoHeroSoulGiftRoot::~GerudoHeroSoulGiftRoot() = default;

bool GerudoHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return HeroSoulGiftRoot::init_(heap);
}

void GerudoHeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // Prepare the lightning stun that notifyAndDisableNearbyAwareness sends to nearby actors.
    auto* actor = getActor();
    auto& payload = mStunSender.mPayload;
    payload.mLock.lock();
    payload.mLink.acquire(actor, false);
    payload.mRadius = cStunRadius;
    payload.mLock.unlock();

    HeroSoulGiftRoot::enter_(params);

    mCanActivate = false;
    mTriggered = false;

    if (auto* awareness = getActor()->getAwareness())
        awareness->enable();

    mCountdown = cActivateDelay;
}

void GerudoHeroSoulGiftRoot::calc_() {
    if (isCurrentChild("待機"))
        storePlayerMtx();

    HeroSoulGiftRoot::calc_();

    if (mCountdown > 0)
        --mCountdown;

    if (!mTriggered)
        mTriggered = checkASTriggerEvent(getActor(), cActivateEventId, nullptr, 0, 0);

    if (mCanActivate && mCountdown <= 0 && mTriggered) {
        if (isCurrentChild("発動")) {
            notifyAndDisableNearbyAwareness();
            mCanActivate = false;
        }
    }

    if (isCurrentChild("待機")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        if (accessor.hasProc() && !act::PlayerBase::isDoingChargeAttack(accessor) &&
            !act::PlayerBase::isSpinAttackActiveMaybe(accessor)) {
            sleepOrChangeToExit();
        }
    }
}

void GerudoHeroSoulGiftRoot::leave_() {
    HeroSoulGiftRoot::leave_();

    if (auto* awareness = getActor()->getAwareness())
        awareness->disable();

    mCanActivate = false;
}

void GerudoHeroSoulGiftRoot::loadParams_() {
    HeroSoulGiftRoot::loadParams_();
    getStaticParam(&mMaxLength_s, "MaxLength");
}

bool GerudoHeroSoulGiftRoot::canActivate() {
    return mCanActivate;
}

bool GerudoHeroSoulGiftRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cKagoLightningMessageType)
        return false;

    if (!isCurrentChild("待機"))
        return false;

    mCanActivate = true;
    return true;
}

void GerudoHeroSoulGiftRoot::notifyAndDisableNearbyAwareness() {
    ksys::act::Actor* actor = getActor();
    ksys::act::AwarenessInstance* awareness = actor->getAwareness();
    ksys::act::ActorLinkConstDataAccess accessor;

    if (awareness) {
        const sead::Vector3f pos = actor->getMtx().getTranslation();

        IsEnemyOrAwarenessSearchTargetFilter filter;
        while (ksys::act::AwarenessSource* source =
                   awareness->getSourcePool().getNextSource(&filter)) {
            if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
                continue;

            if (accessor.isAwarenessSourceDisabled())
                continue;

            const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
            const f32 dx = pos.x - target_pos.x;
            const f32 dy = pos.y - target_pos.y;
            const f32 dz = pos.z - target_pos.z;
            if (sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz) <= *mMaxLength_s) {
                mGiftSender.sendMessage(*accessor.getMessageTransceiverId(), true);
                mStunSender.sendMessage(*accessor.getMessageTransceiverId(), true);
            }
        }

        awareness->disable();
    }

    if (auto* mgr = LastBossMgr::instance()) {
        if (ksys::act::acquireActor(&mgr->getLastBossLink(), &accessor))
            mGiftSender.sendMessage(*accessor.getMessageTransceiverId(), true);
    }
}

}  // namespace uking::ai
