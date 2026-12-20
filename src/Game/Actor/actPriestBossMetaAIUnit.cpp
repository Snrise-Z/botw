#include "Game/Actor/actPriestBossMetaAIUnit.h"

#include <basis/seadNew.h>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/System/actPriestBossSearchBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::act {

const char* sActorNames[] = {
    "Priest_Boss_Normal",
    "Priest_Boss_ShadowClone",
    "Priest_Boss_ShadowClone_Real",
    "Priest_Boss_Giant",
    "Priest_Boss_IronBall",
    "Priest_Boss_AfterImage",
    "Priest_Boss_ShadowClone_Bullet",
    "Priest_Boss_FireArrow",
    "Priest_Boss_IceArrow",
    "Priest_Boss_ElectricArrow",
    "Grave",
};

ksys::MesTransceiverId sMainActorTransceiverId;

// NON_MATCHING: the original inlines the destructors of mPhaseEndStateReceiver and
// mIronBallCtrlReceiver here; those destructors are defined out of line, so this one calls them
// instead. Codegen only.
PriestBossMetaAIUnit::~PriestBossMetaAIUnit() {
    if (mEntries) {
        delete[] mEntries;
        mEntries = nullptr;
        mNumEntries = 0;
    }
}

// NON_MATCHING: register allocation, inlining of the sead string helpers and an extra store of the
// base InstParamPack vtable while constructing the EntryActor array differ; the control flow, call
// sequence and logic are identical.
bool PriestBossMetaAIUnit::createPartsActors(sead::Heap* heap, const PartsActorCreateArg& arg) {
    mMainActorLink.acquire(arg.actor, false);
    sMainActorTransceiverId = *arg.actor->getMesTransceiverId();

    mEntries = new (heap, 8, std::nothrow) EntryActor[cNumEntries];
    mNumEntries = cNumEntries;

    for (s32 i = 0; i < cNumEntries; ++i) {
        EntryActor& entry = mEntries[i];
        sead::FormatFixedSafeString<256> name("Priest_Boss_");
        switch (i) {
        case 0:
            entry.type = 0;
            name.append("Normal");
            break;
        case 1:
            entry.type = 3;
            name.append("Giant");
            break;
        case 2:
            entry.type = 2;
            name.append("ShadowClone_Real");
            break;
        default:
            if (i - 2 <= 8) {
                entry.type = 1;
                name.appendWithFormat("ShadowClone_%d", i - 2);
            } else if (i - 11 <= 7) {
                entry.type = 4;
                name.appendWithFormat("IronBall_%d", i - 11);
            } else if (i - 19 <= 5) {
                entry.type = 5;
                entry.inst_params->add(i - 19, "Count");
                entry.inst_params->add(i - 19, "PatternID");
                name.appendWithFormat("AfterImage_%d", i - 19);
            } else {
                entry.type = 6;
                name.append("ShadowClone_Bullet_%d");
            }
            break;
        }

        if (entry.type <= 2) {
            entry.inst_params->add(*arg.equip_item1, "EquipItem1");
            entry.inst_params->add(*arg.equip_item2, "EquipItem2");
            entry.inst_params->add(mArrowName, "ArrowName");
        } else if (entry.type == 4) {
            entry.inst_params->add(*arg.actor_name, "ActorName");
        }

        entry.inst_params->addModelUser(name);
        entry.inst_params->addPosition(arg.pos);
    }

    for (s32 i = 0; i < mNumEntries; ++i) {
        EntryActor& entry = mEntries[i];
        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            sActorNames[entry.type], ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &entry.inst_params, true, false);
        if (!actor)
            return false;

        switch (entry.type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            if (auto* root_ai = actor->getRootAi()) {
                if (auto* priest_boss = findPriestBossAiInTree(this, root_ai))
                    priest_boss->setPriestBossMetaAIUnit(this);
            }
            break;
        default:
            break;
        }

        if (entry.type == 1)
            actor->clearFadeInCreate();

        if (entry.type == 3) {
            const auto* damage_param = actor->getParam()->getRes().mDamageParam;
            mGiantImpulseThresholdLv2 = damage_param->mImpulseThresholdLv2.ref();
            mGiantImpulseDamageLv2 = damage_param->mImpulseDamageLv2.ref();
            mGiantImpulseDamageLv3 = damage_param->mImpulseDamageLv3.ref();
            entry.base_proc_link.acquire(actor, false);
        }
    }

    mReflectedIronBallTimer = {};
    mWaitThunderTimer = {};
    return true;
}

// NON_MATCHING: the entry scan keeps a running entry pointer and a separate index, while this
// build recomputes the entry address from the clamped index; the searched entries and the result
// are identical.
s32 PriestBossMetaAIUnit::findEntryIndexByActor(ksys::act::Actor* actor) const {
    for (s32 i = 0; i < cNumEntries; ++i) {
        if (getEntry(i)->base_proc_link.hasProcById(actor))
            return i;
    }
    return -1;
}

s32 PriestBossMetaAIUnit::getSearchKind() const {
    if (!mSearch)
        return 0;
    // The original keeps the result on the stack; a volatile copy reproduces that.
    volatile s32 kind = mSearch->getSearchKind();
    return kind;
}

s32 PriestBossMetaAIUnit::getSynchroAttackTypeMaybe() const {
    if (!mSearch)
        return 0;
    // The original keeps the result on the stack; a volatile copy reproduces that.
    volatile s32 type = mSearch->mStartArg;
    return type;
}

s32 PriestBossMetaAIUnit::getFormationIdMaybe() const {
    if (!mSearch)
        return -1;
    return mSearch->mSequence;
}

s32 PriestBossMetaAIUnit::getEntrySearchSlotState(s32 index) const {
    if (!mSearch)
        return 3;
    // The original keeps the result on the stack; a volatile copy reproduces that.
    volatile s32 state = mSearch->getSearchSlotState(index);
    return state;
}

bool PriestBossMetaAIUnit::getFormationPosMaybe(sead::Vector3f* out, s32 index) const {
    if (!mSearch)
        return false;
    mSearch->getSearchPoint(out, index);
    return true;
}

s32 PriestBossMetaAIUnit::getFormationUnitNumber(s32 index) const {
    if (!mSearch)
        return -1;
    return mSearch->mPool.entries.unsafeAt(index - 2)->index;
}

// NON_MATCHING: the inlined entry scan keeps a running entry pointer rather than recomputing the
// entry address from the clamped index; the inspected entries and the result are identical.
bool PriestBossMetaAIUnit::isPairedEntryActorInCalc(ksys::act::Actor* actor) const {
    const s32 index = findEntryIndexByActor(actor);
    for (s32 i = 0; i < mEntryIndexPairs.size(); ++i) {
        const EntryIndexPair& pair = mEntryIndexPairs[i];
        if (pair.a != index)
            continue;

        const s32 paired_index = pair.b;
        if (paired_index < 0 || paired_index >= mNumEntries)
            return false;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&getEntry(paired_index)->base_proc_link, &accessor);
        if (!accessor.hasProc())
            return false;
        return accessor.isStateCalc();
    }
    return false;
}

void PriestBossMetaAIUnit::pushEntryIndexPair(s32 index_a, s32 index_b) {
    mEntryIndexPairs.pushBack({index_a, index_b});
}

// NON_MATCHING: the comparison result is materialised with a conditional select instead of a
// branch to the true case; the returned value is identical.
bool PriestBossMetaAIUnit::isIronBallHitCountReachedMaybe() const {
    if (mIronBallHitCountRequired < 1)
        return false;

    // The original reloads the threshold here; the volatile reference stops the compiler from
    // reusing the value it read for the check above.
    volatile const s32& required = mIronBallHitCountRequired;
    return mIronBallHitCount >= required;
}

bool PriestBossMetaAIUnit::isAttackStartTimeMaybe() const {
    if (mWaitThunderDuration <= 0.0f)
        return false;
    return mWaitThunderTimer.value <= sead::Mathf::epsilon();
}

void PriestBossMetaAIUnit::updatePhaseTimers() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (mNumEntries > 1) {
        ksys::act::acquireActor(&getEntry(1)->base_proc_link, &accessor);
        if (accessor.hasProc() && !accessor.isStopFromStopTimer())
            mWaitThunderTimer.update();
    }
    mReflectedIronBallTimer.update();
}

bool PriestBossMetaAIUnit::isAttackTimerUp() const {
    return mAttackTimer.value <= sead::Mathf::epsilon();
}

// NON_MATCHING: the wait-thunder timer comparison uses the "less or equal" predicate instead of
// "less or same" and the plain-update block is laid out after the linked-actor block; the timers
// updated in each case are identical.
void PriestBossMetaAIUnit::updateAttackTimer() {
    if (mWaitThunderDuration <= 0.0f || mWaitThunderTimer.value > sead::Mathf::epsilon()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (mNumEntries > 1) {
            ksys::act::acquireActor(&getEntry(1)->base_proc_link, &accessor);
            if (accessor.hasProc() && !accessor.isStopFromStopTimer())
                mAttackTimer.update();
        }
        return;
    }

    mAttackTimer.update();
}

// NON_MATCHING: the two proc pointers are compared before the temporary accessor is released
// instead of after; the compared actors and the result are identical.
bool PriestBossMetaAIUnit::isReflectedIronBallMaybe(
    const ksys::act::ActorLinkConstDataAccess* accessor) {
    if (mReflectedIronBallTimer.value <= sead::Mathf::epsilon())
        return false;
    if (!mReflectedIronBallLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess local;
    ksys::act::acquireActor(&mReflectedIronBallLink, &local);
    if (local.getProc() == accessor->getProc())
        return true;
    return false;
}

// NON_MATCHING: the command locals are kept in registers instead of on the stack, so the stack
// frame is larger and the receiver blocks are laid out in a different order; the commands handled
// and the flags, links and timers they update are identical.
bool PriestBossMetaAIUnit::handleReceivedMessages(const ksys::Message& message) {
    if (mBossBattleRoomRotateReceiver.receive(message)) {
        const u32 command = mBossBattleRoomRotateReceiver.getCommand();
        if (command == 5) {
            mFlags.resetBit(Flag(Flag::IsBossBattleRoomRotating));
        } else if (command == 4) {
            mFlags.setBit(Flag(Flag::IsBossBattleRoomRotating));
            mBossBattleRoomRotation = mBossBattleRoomRotateReceiver.getRotation();
        }
    }

    if (mBananaModeReceiver.receive(message)) {
        switch (mBananaModeReceiver.getCommand()) {
        case 0:
            mFlags.setBit(Flag(Flag::IsBananaModeRequested));
            break;
        case 1:
            if (mBananaModeReceiver.getFlag())
                mFlags.setBit(Flag(Flag::IsBananaModeStarted));
            else
                mFlags.resetBit(Flag(Flag::IsBananaModeStarted));
            break;
        case 2:
            if (mBananaModeReceiver.getFlag()) {
                mFlags.setBit(Flag(Flag::IsBananaMode));
            } else {
                mFlags.resetBit(Flag(Flag::IsBananaMode));
                if (mFlags.isOnBit(Flag(Flag::IsBananaModeStarted)))
                    mFlags.resetBit(Flag(Flag::IsBananaModeStarted));
            }
            break;
        default:
            break;
        }
    }

    if (mIronBallCtrlReceiver.receive(message)) {
        switch (mIronBallCtrlReceiver.getCommand()) {
        case 3:
            mReflectedIronBallLink = mIronBallCtrlReceiver.mLink;
            if (mReflectedIronBallLink.hasProc())
                mReflectedIronBallTimer.reset(60.0f);
            break;
        case 2: {
            const f32 wait = static_cast<f32>(mIronBallCtrlReceiver.getWaitThunderTime());
            mWaitThunderTimer.reset(wait);
            mWaitThunderDuration = wait;
            break;
        }
        default:
            break;
        }

        mIronBallCtrlReceiver.mReceived = false;
        mIronBallCtrlReceiver.mLink.reset();
        mIronBallCtrlReceiver.resetPayload();
        return true;
    }

    if (mPhaseEndStateReceiver.receive(message)) {
        s32 phase = mPhaseEndStateReceiver.getPhaseIndex();
        if (static_cast<u32>(phase) >= 5)
            phase = 0;

        const u32 command = mPhaseEndStateReceiver.getCommand();
        s32 delta;
        switch (command) {
        case 1:
            delta = 1;
            break;
        case 2:
            delta = -1;
            break;
        default:
            return true;
        }

        PhaseStateCount& state = mPhaseEndState[phase];
        state.message_count = static_cast<u8>(state.message_count + delta);
        state.message_received = 1;
        return true;
    }

    return false;
}

}  // namespace uking::act
