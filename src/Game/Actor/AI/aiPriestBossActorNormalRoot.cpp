#include "Game/Actor/AI/aiPriestBossActorNormalRoot.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/AI/aiPriestBossActorRoot.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actTargetInfo.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::ai {

// The original emits this destructor in the same translation unit as the normal root's
// destructors, which inline it.
MessageSenderPriestBossModeChanged::~MessageSenderPriestBossModeChanged() = default;

PriestBossActorNormalRoot::PriestBossActorNormalRoot(const InitArg& arg)
    : PriestBossActorRoot(arg), mModeChangedSender(*mActor) {}

PriestBossActorNormalRoot::~PriestBossActorNormalRoot() = default;

bool PriestBossActorNormalRoot::init_(sead::Heap* heap) {
    if (!PriestBossActorRoot::init_(heap))
        return false;

    mFlags.makeAllZero();
    return true;
}

// NON_MATCHING: codegen only. The compiler gives the bit-index temporaries of the flag tests
// different stack slots and emits the (commutative) operands of the AND/OR ending each flag test
// in the opposite order. All calls, branches and values are identical.
void PriestBossActorNormalRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossActorRoot::enter_(params);

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        ksys::act::BaseProcLink* link = &uking::act::PlayerInfo::getSomeProcLink();
        const sead::Matrix34f* mtx = &accessor.getActorMtx();
        const sead::Vector3f* pos = ksys::act::acc::getPosition2(accessor);
        uking::act::setTargetInfoMaybe(&enemy->getTargetInfo(), link, mtx, pos);
        // The target-acquisition state the boss stores after updating its target; the meaning of
        // the individual state numbers is not known yet.
        enemy->getTargetInfo().mState = 5;
    }

    if (!mFlags.isOnBit(Flag(Flag::HasResetWeaponBufIndex))) {
        *mEquipWeaponBufIndex_a = -1;
        mFlags.setBit(Flag(Flag::HasResetWeaponBufIndex));
    }

    changeToSyncOrNormalMode(false);
}

void PriestBossActorNormalRoot::leave_() {
    PriestBossActorRoot::leave_();
}

void PriestBossActorNormalRoot::loadParams_() {
    PriestBossActorRoot::loadParams_();
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
}

// NON_MATCHING: codegen only. The compiler folds the failed-child test into a negation of its
// result instead of branching to the shared false-return block, and gives the bit-index
// temporaries of the flag tests their own stack slots instead of reusing the child-name
// temporary's slot. The control flow and all values are identical.
bool PriestBossActorNormalRoot::tryChangeToBananaMode() {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    if (isCurrentChild("バナナモード")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            return false;
        return true;
    }

    if (getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsBananaModeRequested)))
        return false;

    if (!isChangeable() && !isFinished() && !isFailed())
        return false;

    if (!getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::HasBaitItem)))
        return false;

    changeChild("バナナモード", nullptr);
    return true;
}

// NON_MATCHING: codegen only. The compiler loads the type-check slot before the runtime type info
// guard check and shifts the child parameter pack and the weapon-name string temporaries to
// different frame offsets; it also keeps the weapon buffer index in a different register and emits
// the (commutative) operands of the OR ending the flag updates in the opposite order. All calls,
// branches and values are identical.
void PriestBossActorNormalRoot::equipBossWeapons() {
    auto* actor = mActor;
    auto* enemy =
        actor->checkDerivedRuntimeTypeInfo(uking::act::Enemy::getRuntimeTypeInfoStatic()) ?
            static_cast<uking::act::Enemy*>(actor) :
            nullptr;

    if (enemy->getWeapons()->getEquippedWeapon(0)) {
        enemy->getWeapons()->getEquippedWeapon(0)->deleteLater(
            ksys::act::BaseProc::DeleteReason::Normal);
        enemy->dropWeapon(0, &sead::Vector3f::zero, false, false, nullptr, false);
        mFlags.setBit(Flag(Flag::HasDroppedWeaponSlot0));
    }

    if (enemy->getWeapons()->getEquippedWeapon(1)) {
        enemy->getWeapons()->getEquippedWeapon(1)->deleteLater(
            ksys::act::BaseProc::DeleteReason::Normal);
        enemy->dropWeapon(1, &sead::Vector3f::zero, false, false, nullptr, false);
        mFlags.setBit(Flag(Flag::HasDroppedWeaponSlot1));
    }

    const sead::SafeString bow_name = "Weapon_Bow_029";
    const sead::SafeString sword_name = "Weapon_Sword_015";

    uking::act::ActorInstParams params;
    params->addPosition(uking::act::sBattleAreaGroundPos);
    params->add(-1, "Life");
    params->add(false, "IsPlayerPut");

    auto* bow = ksys::act::ActorCreator::instance()->createActor(
        bow_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
        false);
    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(bow)) {
        enemy->setWeaponProcLink(0, weapon);
    } else {
        bow->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    auto* sword = ksys::act::ActorCreator::instance()->createActor(
        sword_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
        false);
    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(sword)) {
        enemy->setWeaponProcLink(1, weapon);
    } else {
        sword->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    *mEquipWeaponBufIndex_a = -1;
}

// NON_MATCHING: codegen only. The compiler places the mode-name string temporary and the child
// parameter pack eight bytes lower in the frame than the original, so the frame-relative loads
// and stores use different offsets. All calls, branches and values are identical.
void PriestBossActorNormalRoot::changeToSyncOrNormalMode(bool from_sync_mode) {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    if (!getPriestBossMetaAIUnit())
        return;

    if (getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsSyncMode)) &&
        !isCurrentChild("シンクロモード")) {
        changeChild("シンクロモード", nullptr);
        sendModeMessageToMetaActor(2);
        return;
    }

    if (!getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsSyncMode)) &&
        !isCurrentChild("通常モード")) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(from_sync_mode, "FromSyncMode", -1);
        changeChild("通常モード", &pack);
        sendModeMessageToMetaActor(1);
    }
}

void PriestBossActorNormalRoot::sendModeMessageToMetaActor(s64 mode) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (getPriestBossMetaAIUnit()->acquireActor(&accessor)) {
        auto* actor = mActor;
        mModeChangedSender.mPayload.mLock.lock();
        mModeChangedSender.mPayload.mMode = mode;
        mModeChangedSender.mPayload.mLink.acquire(actor, false);
        mModeChangedSender.mPayload.mLock.unlock();
        mModeChangedSender.sendMessage(*accessor.getMessageTransceiverId(), false);
    }
}

// NON_MATCHING: codegen only. The compiler folds the conjunction of the sync-mode flag and the
// current child check into the branch condition instead of keeping its boolean result, and gives
// the bit-index and child-name temporaries different stack slots. All calls, branches and values
// are identical.
void PriestBossActorNormalRoot::calc_() {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    PriestBossActorRoot::calc_();

    if (getPriestBossMetaAIUnit()) {
        if (tryChangeToBananaMode())
            return;

        if (isCurrentChild("攻撃変更の間")) {
            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed())
                changeToSyncOrNormalMode(true);
        } else {
            const bool in_sync_child =
                getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsSyncMode)) &&
                isCurrentChild("シンクロモード");
            if (in_sync_child)
                return;

            if (!getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsSyncMode)) &&
                isCurrentChild("通常モード"))
                return;

            changeChild("攻撃変更の間", nullptr);
        }
    } else if (!isCurrentChild("通常モード")) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "FromSyncMode", -1);
        changeChild("通常モード", &pack);
    }
}

}  // namespace uking::ai
