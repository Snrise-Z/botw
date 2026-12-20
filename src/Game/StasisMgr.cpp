#include "Game/StasisMgr.h"

#include <algorithm>

#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Util.h>

#include <gsys/gsysModelMgr.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/RuneMgr.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPlayer.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace ksys::gfx {

/// Applies the stasis special effect to @a model. The original symbol is unnamed (0x7100f1d9b4);
/// only its behaviour is known, so the name is a guess.
/// The body has not been decompiled yet; only its signature is known.
f32 applyModelSpecialEffect(gsys::ModelMgr* mgr, gsys::Model* model, bool enabled, f32 rate);

}  // namespace ksys::gfx

namespace uking {

namespace {

uking::act::StasisDamageRecord* getDamageRecord(StasisMgr::TargetEntry& entry) {
    return reinterpret_cast<uking::act::StasisDamageRecord*>(entry.mDamageRecord);
}

bool isHandleValid(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// Kills the ELink event held by @a handle, logging the asset key name.
void killELink(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::kill(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::kill(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->kill();
}

}  // namespace

f32 getStasisFlashRate() {
    return 0.7f;
}

f32 StasisMgr::getCooldownRatio() {
    return std::max(mCooldownTimer * mCooldownRate, 0.0f);
}

int StasisMgr::handleMessage(const ksys::Message& message) {
    return 1;
}

void StasisMgr::clearStasisDamageRecord(uking::act::StasisDamageRecord** record) {
    *record = nullptr;
}

// NON_MATCHING: codegen only; the current entry is kept in an extra callee-saved register and
// reused in the return path, while the original recomputes its address there from the index.
xlink2::HandleELink* StasisMgr::getTargetELinkForActor(ksys::act::Actor* actor) {
    for (auto& entry : mEntries) {
        if (entry.mLink.hasProcById(actor))
            return &entry.mTargetELink;
    }
    return nullptr;
}

uking::act::StasisDamageRecord* StasisMgr::getStasisDamageRecordByActor(ksys::act::BaseProc* proc) {
    for (auto& entry : mEntries) {
        if (entry.mLink.hasProcById(proc))
            return getDamageRecord(entry);
    }
    return nullptr;
}

// NON_MATCHING: codegen only; the temporary message object is placed in a different stack slot
// (this also affects the non-virtual thunk that the compiler generates for this function).
void StasisMgr::sendMessageToActor(ksys::act::Actor* actor, s32 message,
                                   bool on_processing_thread) {
    const ksys::MessageType type = message;
    if (on_processing_thread) {
        mTransceiver.sendMessageOnProcessingThread(*actor->getMesTransceiverId(), type, nullptr,
                                                   true);
    } else {
        mTransceiver.sendMessage(*actor->getMesTransceiverId(), type, nullptr, true);
    }
}

void StasisMgr::initStasisTargetEntry(TargetEntry& entry, ksys::act::Actor* actor) {
    entry.mLink.acquire(actor, false);
    uking::act::resetStasisDamageRecord(getDamageRecord(entry));
    killELink(entry.mVectorEffect.mELink);
}

// NON_MATCHING: codegen only; the temporary message object is placed in a different stack slot.
void StasisMgr::toggleStasisOnActor(ksys::act::Actor* actor) {
    if (!actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget)) {
        if (!mIsActive && ksys::act::canBeStasised(actor, false)) {
            mTransceiver.sendMessage(*actor->getMesTransceiverId(), ksys::MessageType(0x3000003),
                                     nullptr, true);
        }
    } else if (mIsActive) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mEntries[0].mLink, &accessor);
        mTransceiver.sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x3000004),
                                 nullptr, true);
    }
}

s32 StasisMgr::setLockedTraceEffectMtx(const sead::Matrix34f& mtx, s32 index) {
    const s32 slot = static_cast<u32>(index) < cNumTargets ? index : 0;

    auto& handle = mTraceEffects[slot];
    auto* event = static_cast<xlink2::EventELink*>(handle.getEvent());
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return -1;

    auto& param = event->getDelayEmitParam();
    param.matrix34f = mtx;
    param.scale.set(1.0f, 1.0f, 1.0f);
    param.flag1.setBit(3);
    return index;
}

// NON_MATCHING: codegen only; the trace-effect scan is if-converted and its register allocation
// differs, and the matrix stores are scheduled differently. The returned slot index is identical.
s32 StasisMgr::emitLockedTraceEffect(const sead::Matrix34f& mtx) {
    s32 index = 0;
    for (auto& effect : mTraceEffects) {
        if (!isHandleValid(effect))
            break;
        ++index;
    }
    if (index == cNumTargets)
        return -1;

    mTraceEffects[index] = ksys::eft::searchAndEmitELink(
        ksys::reaction::ReactionMgr::instance()->getHitProc(), "BitaLocked_Trace");
    return setLockedTraceEffectMtx(mtx, index);
}

// NON_MATCHING: codegen only; register allocation and instruction scheduling differ throughout.
void StasisMgr::emitLockedVectorEffectForRecord(ksys::act::Actor* actor,
                                                uking::act::StasisDamageRecord* record) {
    s32 index = -1;
    for (s32 i = 0; i < cNumTargets; ++i) {
        if (getDamageRecord(mEntries[i]) == record) {
            index = i;
            break;
        }
    }
    if (index < 0)
        return;

    auto* hitProc = ksys::reaction::ReactionMgr::instance()->getHitProc();
    if (actor->getDamageMgr()) {
        auto* elink_user = hitProc->getXLink()->mELinkUserInstance;
        const f32 ratio = actor->getDamageMgr()->getStasisBlowPowerRatio();
        if (elink_user)
            elink_user->setPropertyValue(4, ratio);
    }

    auto& entry = mEntries[index];
    entry.mCs.lock();
    killELink(entry.mVectorEffect.mELink);
    ksys::xlink::xlinkSearchAndEmit(hitProc, "BitaLocked_Vector", ksys::xlink::SearchType::ELink,
                                    &entry.mVectorEffect);
    entry.mCs.unlock();

    updateStasisTargetEffects(entry);
}

// NON_MATCHING: codegen only; the float comparisons use different (equivalent) conditional
// predicates, register allocation and stack slot placement differ, and the entry-tracking scan is
// strength-reduced from recomputing index*0x318 to a running pointer.
void StasisMgr::updateStasisTarget(uking::act::PlayerBase* player) {
    updateStasisCountdown();
    mWasActive = false;

    bool applied = false;
    ksys::act::Actor* target = nullptr;
    auto* rune_mgr = RuneMgr::instance();

    if (rune_mgr) {
        if (mIsStasisRuneActive) {
            if (rune_mgr->isRuneReady() && getCooldownRatio() <= 0.0f) {
                target = rune_mgr->getRuneTargetActor();
                if (target && ksys::act::canBeStasised(target, false)) {
                    if (mStasisTargetLink.hasProcById(target)) {
                        applied = true;
                    } else {
                        // Tell the previous target that stasis was removed.
                        {
                            ksys::act::ActorLinkConstDataAccess accessor;
                            ksys::act::acquireActor(&mStasisTargetLink, &accessor);
                            mNotifiedStasisOffActors.clear();
                            mTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                     ksys::MessageType(0x3000006), nullptr, true);
                            mStasisTargetLink.reset();
                        }

                        bool already_tracked = false;
                        if (mIsActive) {
#pragma clang loop unroll(disable)
                            for (s32 i = 0; i < cNumTargets; ++i) {
                                if (mEntries[i].mLink.hasProcById(target)) {
                                    already_tracked = true;
                                    break;
                                }
                            }
                        } else {
                            already_tracked = true;
                        }

                        if (already_tracked) {
                            mStasisTargetLink.acquire(target, false);
                            mNotifiedStasisOnActors.clear();
                            mTransceiver.sendMessage(*target->getMesTransceiverId(),
                                                     ksys::MessageType(0x3000005), nullptr, true);
                            applied = true;
                        } else {
                            target = nullptr;
                            mWasActive = true;
                        }
                    }
                }
            }

            if (rune_mgr->isScopeActive()) {
                if (target && rune_mgr->isRunePutAway()) {
                    mIsStasisRuneActive = false;
                    toggleStasisOnActor(target);
                }
            } else {
                mIsStasisRuneActive = false;
            }
        } else if (getCooldownRatio() <= 0.0f &&
                   rune_mgr->checkIsSelectedRuneAndCanUse(3, player) && rune_mgr->isScopeActive()) {
            mIsStasisRuneActive = true;
        }
    }

    if (applied)
        return;

    if (mStasisTargetLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mStasisTargetLink, &accessor);
        mNotifiedStasisOffActors.clear();
        mTransceiver.sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x3000006),
                                 nullptr, true);
        mStasisTargetLink.reset();
    }
}

// NON_MATCHING: codegen only; register allocation and instruction scheduling differ throughout.
// The 16-iteration scans over the target entries are unrolled and the message type dispatch is
// if-converted into a jump table; the message parameter is spilled instead of kept in a register.
// The special-effect blend rate is the 0.01f constant the original loads from read-only data.
int StasisMgr::receiveMessage(ksys::act::Actor* actor, const ksys::Message& message) {
    auto* model = actor->getModel();
    uking::act::PlayerBase* player = nullptr;
    if (auto* player_info = uking::act::PlayerInfo::instance())
        player = player_info->getPlayer();

    const u32 type = message.getType().value;

    if (type == 0x3000004) {
        if (!actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget))
            return 0;

        for (s32 i = 0; i < cNumTargets; ++i) {
            auto& entry = mEntries[i];
            if (!entry.mLink.hasProcById(actor))
                continue;

            if (model)
                uking::act::resetStasisFlashColor(getDamageRecord(entry), model);
            entry.mLink.reset();
            killELink(entry.mVectorEffect.mELink);

            if (i == 0) {
                releaseAllStasisTargets(true);
                if (actor->isCalc())
                    actor->setFlag(ksys::act::Actor::ActorFlag::IsStasisTarget);
                if (message.getUserData() == nullptr)
                    RuneMgr::instance()->setHandled();
            }
        }

        actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsGearMgrTarget);
        if (player) {
            const auto* params = player->getParam()
                                     ->getRes()
                                     .mGParamList->get<ksys::res::GParamListObjType::Player>();
            actor->mStasisCancelDeleteWaitTime = params->mStopTimerCancelDeleteWaitTime.ref();
        }
        if (model) {
            ksys::gfx::applyModelSpecialEffect(gsys::ModelMgr::instance(), model, false, 0.0f);
            actor->resetStasisFlags(8);
            actor->resetStasisFlags(0x10);
        }
        return 1;
    }

    if (type == 0x3000003) {
        if (!player)
            return 0;
        if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget))
            return 0;

        if (!mIsActive) {
            initStasisTargetEntry(mEntries[0], actor);
            mIsActive = true;
            mIsStasisApplied = true;
            mStasisHitCount = 0;
            actor->setFlag(ksys::act::Actor::ActorFlag::IsStasisTarget);
            RuneMgr::instance()->setHandled();
        } else {
            s32 i = 0;
            for (; i < cNumTargets; ++i) {
                if (!mEntries[i].mLink.hasProc())
                    break;
            }
            if (i == cNumTargets)
                return 0;
            initStasisTargetEntry(mEntries[i], actor);
        }

        const auto* params =
            player->getParam()->getRes().mGParamList->get<ksys::res::GParamListObjType::Player>();

        f32 time;
        if (ksys::act::hasStopTimerShortTag(actor))
            time = params->mStopTimerShortTime.ref();
        else if (ksys::act::hasStopTimerMiddleTag(actor))
            time = params->mStopTimerMiddleTime.ref();
        else
            time = params->mStopTimerLongTime.ref();

        const s32 duration =
            static_cast<s32>(sead::Mathf::max(static_cast<f32>(static_cast<s32>(time)), 1.0f));
        if (mStasisTimer <= 0.0f || mStasisTimer > static_cast<f32>(duration)) {
            mStasisTimer = static_cast<f32>(duration);
            mStasisDuration = duration;
            mStasisTimerScale = 1.0f / static_cast<f32>(duration);
        }

        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsGearMgrTarget);
        if (model) {
            ksys::gfx::applyModelSpecialEffect(gsys::ModelMgr::instance(), model, false, 0.01f);
            if (ksys::act::canBeStasised(actor, false))
                actor->setStasisFlags(8);
            actor->resetStasisFlags(0x10);
        }

        mTransceiver.sendMessageOnProcessingThread(*actor->getMesTransceiverId(),
                                                   ksys::MessageType(0x8000002), nullptr, true);

        if (auto* map_obj = actor->getMapObject()) {
            auto* link_data = map_obj->getLinkData();
            if (!link_data)
                return 1;
            sendMessageToLinkedNonRopeActors(link_data->mLinksToSelf, 0x3000003, true);
            sendMessageToLinkedNonRopeActors(link_data->mLinksCs, 0x3000003, true);
        }
        return 1;
    }

    if (type == 0x3000005) {
        for (s32 i = 0; i < mNotifiedStasisOnActors.size(); ++i) {
            if (mNotifiedStasisOnActors(i) == actor)
                return 0;
        }
        if (mNotifiedStasisOnActors.isFull())
            return 0;
        mNotifiedStasisOnActors.pushBack(actor);
        if (ksys::act::canBeStasised(actor, false))
            actor->setStasisFlags(0x10);
        return 1;
    }

    if (type == 0x3000006) {
        for (s32 i = 0; i < mNotifiedStasisOffActors.size(); ++i) {
            if (mNotifiedStasisOffActors(i) == actor)
                return 0;
        }
        if (mNotifiedStasisOffActors.isFull())
            return 0;
        mNotifiedStasisOffActors.pushBack(actor);
        actor->resetStasisFlags(0x10);
        return 1;
    }

    return 0;
}

}  // namespace uking
