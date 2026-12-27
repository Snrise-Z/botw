#include "Game/Actor/actSiteBoss.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Damage/actSiteBossDamageStatus.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

namespace {

// Forces the compiler to emit the out-of-line copies of the inline RTTI overrides, which other
// translation units inline (as in the original). The copies are needed because SiteBoss has no
// key function yet: its constructor and destructor are not decompiled.
__attribute__((used, optnone)) bool
checkSiteBossRuntimeTypeInfo(const SiteBoss* boss,
                             const sead::RuntimeTypeInfo::Interface* type_info) {
    return boss->SiteBoss::checkDerivedRuntimeTypeInfo(type_info);
}
__attribute__((used, optnone)) const sead::RuntimeTypeInfo::Interface*
getSiteBossRuntimeTypeInfo(const SiteBoss* boss) {
    return boss->SiteBoss::getRuntimeTypeInfo();
}

/// Fades out the ELink event held by `handle`, logging the asset key name.
void fadeELink(xlink2::HandleELink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

/// Fades out the SLink event held by `handle`, logging the asset key name.
void fadeSLink(xlink2::HandleSLink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

}  // namespace

void SiteBoss::emitElecELinks() {
    if (mFlags.isOnBit(4))
        mElecSwordELink = ksys::eft::searchAndEmitELink(this, "Elec_Sword");
    if (mFlags.isOnBit(5))
        mElecShieldELink = ksys::eft::searchAndEmitELink(this, "Elec_Shield");
}

void SiteBoss::fadeLightShieldELink() {
    fadeELink(mLightShieldELink, -1);
}

// NON_MATCHING: the frame is set up lazily inside the emit branch (shrink-wrapping) and the handle
// is addressed through an adjusted pointer, while the original sets up the frame and addresses
// the handle directly; the logic is identical.
void SiteBoss::emitLightShieldELink() {
    auto* event = mLightShieldELink.getEvent();
    if (event == nullptr || event->getCreateId() != u32(mLightShieldELink.getCreateId()))
        mLightShieldELink = ksys::eft::searchAndEmitELink(this, "LightShield");
}

void SiteBoss::emitElecSwordSLink() {
    auto* event = mElecSwordSLink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mElecSwordSLink.getCreateId()))
        return;

    ksys::snd::emitSLink(this, "Elec_Sword", &mElecSwordSLink);
}

void SiteBoss::fadeElecSwordSLink() {
    fadeSLink(mElecSwordSLink, -1);
}

// NON_MATCHING: the unused state argument of Enemy::getElementState is materialised and the
// message type temporary is placed at a different stack offset; the logic and every call are
// identical.
bool SiteBoss::playHPDemoIfNeeded(const sead::SafeString& demo_name,
                                  const sead::SafeString& normal_entry,
                                  const sead::SafeString& at_down_entry, bool, f32 hp_rate) {
    playHPDemoIfNeededInitEvents(demo_name, normal_entry, at_down_entry);

    // The life value is only ignored while it is unknown; the demo is not played at 0 life.
    s32 current_life = 1;
    if (s32* life = getLife()) {
        current_life = *life;
        if (current_life == 0)
            return false;
    }

    if (mFlags.isOn(0x500))
        return false;

    if (current_life == mLastHpDemoLife)
        return false;

    if (!checkHpRate(this, hp_rate))
        return false;

    if (mFlags.isOffBit(6)) {
        mFlags.setBit(6);
        if (auto* bgm_mgr = ksys::snd::getBgmMgr())
            bgm_mgr->stop(ksys::snd::BgmFadeType::Normal);
    }

    if (mStateFlags.isOnBit(9) && mFlags.isOnBit(27)) {
        removeTgtRigidBodiesFromWorld(this);
        mFlags.setBit(18);
        return false;
    }

    ksys::evt::ResidentEvent& hp_demo =
        mStateFlags.isOnBit(9) ? mHpDemoAtDownEvent : mHpDemoNormalEvent;
    if (!hp_demo.callEvent(true))
        return false;

    if (mHpDemoNormalEvent.isLoaded())
        mHpDemoNormalEvent.unloadEvent();
    if (mHpDemoAtDownEvent.isLoaded())
        mHpDemoAtDownEvent.unloadEvent();

    mFlags.set(0x180);

    mTalkHint.closeMessage();
    mTalkHint.mIsShowing = false;

    mLastHpDemoLife = static_cast<s32>(static_cast<f32>(getMaxHp()) * hp_rate);

    // Tell the player's actor that the demo is starting.
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&PlayerInfo::getSomeProcLink(), &accessor);
    sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x080000b2), nullptr,
                     true);

    if (auto* cc = getCharacterController()) {
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }

    if (auto* status =
            sead::DynamicCast<SiteBossDamageStatus>(static_cast<DamageStatus*>(getElementState(0))))
        status->stopElectricShockEffect();

    mStateFlags.resetBit(13);
    removeTgtRigidBodiesFromWorld(this);
    mFlags.setBit(18);
    sleepNonPartsChildActors();
    return true;
}

void SiteBoss::playHPDemoIfNeededInitEvents(const sead::SafeString& demo_name,
                                            const sead::SafeString& normal_entry,
                                            const sead::SafeString& at_down_entry) {
    if (mFlags.isOnBit(25))
        return;

    mFlags.setBit(25);

    ksys::evt::Metadata normal_metadata(demo_name.cstr(), normal_entry.cstr(), "");
    mHpDemoNormalEvent.initWithEvent_(this, &normal_metadata);
    mHpDemoNormalEvent.loadEvent();

    ksys::evt::Metadata at_down_metadata(demo_name.cstr(), at_down_entry.cstr(), "");
    mHpDemoAtDownEvent.initWithEvent_(this, &at_down_metadata);
    mHpDemoAtDownEvent.loadEvent();
}

void SiteBoss::sleepNonPartsChildActors() {
    for (auto& entry : *getPartsActorList()) {
        auto& link = entry->mLink;
        if (!link.hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.hasTag(ksys::act::tags::SiteBossParts))
            continue;
        if (accessor.isStateCalc())
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    mChildActors.sleepChildLinks();
}

void SiteBoss::deletePartsChildActors() {
    for (auto& entry : *getPartsActorList()) {
        auto& link = entry->mLink;
        if (!link.hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (!accessor.hasTag(ksys::act::tags::SiteBossParts))
            continue;
        if (accessor.isStateCalc())
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    mChildActors.deleteLaterChildLinks();
}

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void SiteBoss::sendMessageToLinkedActors(SiteBoss* boss, ksys::act::Actor* sender) {
    if (!boss)
        return;

    for (auto& entry : *boss->getPartsActorList()) {
        auto& link = entry->mLink;
        if (!link.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        sender->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x0800002f),
                                 nullptr, true);
    }
}

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void SiteBoss::sendMessageToLinkedCalcActors(SiteBoss* boss, ksys::act::Actor* sender) {
    if (!boss)
        return;

    for (auto& entry : *boss->getPartsActorList()) {
        auto& link = entry->mLink;
        if (!link.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (!accessor.isStateCalc())
            continue;
        sender->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000030),
                                 nullptr, true);
    }
}

void SiteBoss::placeAndAttachPartsActor(SiteBoss* boss, ksys::act::BaseProc* parent,
                                        const sead::SafeString& name) {
    if (!boss)
        return;

    if (!ksys::act::getActorPartsActor(boss->getPartsActorList(), name).hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(boss->getPartsActorList(), name),
                            &accessor);
    if (!accessor.isStateSleep())
        return;

    accessor.setProperties(boss->mMtx, nullptr, nullptr, nullptr, false, 0, -1);
    if (!parent->getConnectedCalcChild())
        accessor.setThisActorAsChild(parent, false);
}

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void SiteBoss::sendMsgToPartsActor(SiteBoss* boss, const sead::SafeString& name) {
    if (!boss)
        return;

    if (!ksys::act::getActorPartsActor(boss->getPartsActorList(), name).hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(boss->getPartsActorList(), name),
                            &accessor);
    boss->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                           nullptr, true);
}

void SiteBoss::sleepPartsActor(SiteBoss* boss, const sead::SafeString& name) {
    if (!boss)
        return;

    if (!ksys::act::getActorPartsActor(boss->getPartsActorList(), name).hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(boss->getPartsActorList(), name),
                            &accessor);
    accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

bool SiteBoss::isPartsActorCalc(ksys::act::Actor* actor, const sead::SafeString& name) {
    auto* boss = sead::DynamicCast<SiteBoss>(actor);
    if (!boss)
        return false;

    if (!ksys::act::getActorPartsActor(boss->getPartsActorList(), name).hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(boss->getPartsActorList(), name),
                            &accessor);
    return accessor.isStateCalc();
}

void SiteBoss::unloadResidentEvents() {
    if (mHpDemoNormalEvent.isLoaded())
        mHpDemoNormalEvent.unloadEvent();
    if (mHpDemoAtDownEvent.isLoaded())
        mHpDemoAtDownEvent.unloadEvent();
}

}  // namespace uking::act
