#include "Game/Actor/AI/aiOctarockBattle.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

OctarockBattle::OctarockBattle(const InitArg& arg) : ShootingEnemyBattle(arg) {}

// Calling the trivial member destructors explicitly keeps the compiler from folding this into a
// bare tail-call to the base destructor, so the complete-object destructor updates the vtable
// first, exactly like the original.
OctarockBattle::~OctarockBattle() {
    mShootActorKey_s.~SafeStringBase();
    mVacuumPartsKey_s.~SafeStringBase();
}

bool OctarockBattle::init_(sead::Heap* heap) {
    if (!ShootingEnemyBattle::init_(heap))
        return false;

    mSavedOutScreenAttackCount = 0;
    return true;
}

void OctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootingEnemyBattle::enter_(params);
    mOutScreenAttackCount = mSavedOutScreenAttackCount;

    if (!*mIsFirstAttackIntervalZero_s)
        return;

    // Only reset the attack interval for a real, non-combat entry.
    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        setAttackInterval(0);
    }
}

void OctarockBattle::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("吐き出し攻撃") || isCurrentChild("画面外吐き出し攻撃")) {
        if (!mIsInCameraView && !isOutOfCameraView())
            mIsInCameraView = true;

        if (child->isFinished() || child->isFailed()) {
            if (child->isFailed()) {
                setFailed();
            } else {
                resetAttackIntervalTimer();
                changeToBattlePrepare();
            }
        } else {
            const bool in_camera = mIsInCameraView;
            const sead::Vector3f* target_center = getEnemyTargetCenterPos(mActor);
            if (in_camera) {
                child->setDynamicParam(*target_center, "TargetPos");
            } else {
                const sead::Vector3f pos = *target_center + mOutScreenAttackOffset;
                child->setDynamicParam(pos, "TargetPos");
            }
        }
    } else {
        ShootingEnemyBattle::calc_();
    }

    child->setDynamicParam(*getEnemyTargetVelocity(mActor), "TargetVel");
}

void OctarockBattle::leave_() {
    mSavedOutScreenAttackCount = mOutScreenAttackCount;
    ShootingEnemyBattle::leave_();
}

void OctarockBattle::loadParams_() {
    ShootingEnemyBattle::loadParams_();
    getStaticParam(&mActorDisplayRadius_s, "ActorDisplayRadius");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mIsAttackOnlyOutScreen_s, "IsAttackOnlyOutScreen");
    getStaticParam(&mIsHideMode_s, "IsHideMode");
    getStaticParam(&mIsFirstAttackIntervalZero_s, "IsFirstAttackIntervalZero");
    getStaticParam(&mIsLostAttack_s, "IsLostAttack");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
}

// NON_MATCHING: codegen only. The three components of the actor position are stored with a
// store-pair instruction instead of one by one; the value, the calls and the branches are the same.
bool OctarockBattle::canAttack() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), mVacuumPartsKey_s);
    if (!link.hasProc()) {
        auto& shoot_link =
            ksys::act::getActorPartsActor(enemy->getPartsActorList(), mShootActorKey_s);
        if (!shoot_link.hasProc())
            return false;

        // The shot actor has to be asleep before the attack can start.
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&shoot_link, &accessor);
        if (!accessor.isStateSleep())
            return false;
    }

    if (!mActor->getConnectedCalcChild())
        return false;

    // Attacks are only allowed while the target is in the proper state or was lost.
    const s32 target_state = enemy->getTargetInfo().mState;
    if (target_state != 2 && target_state != 5 && !*mIsLostAttack_s)
        return false;

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
    const f32 dx = pos.x - target_pos->x;
    const f32 dy = pos.y - target_pos->y;
    const f32 dz = pos.z - target_pos->z;
    if (!(dx * dx + dy * dy + dz * dz >= *mAttackDistMin_s * *mAttackDistMin_s))
        return false;

    if (*mIsAttackOnlyOutScreen_s && visibilityCheckMaybe(pos, *mActorDisplayRadius_s))
        return false;

    if (!isTargetInAttackAngle())
        return false;

    return tryStartGlobalNoAtkTime();
}

// NON_MATCHING: codegen only. The compiler places the InlineParamPack local 0x18 bytes higher in
// the frame than the original and shifts the addVec3 and parts-lookup temporaries accordingly;
// the control flow, the calls and the child transitions are the same.
void OctarockBattle::changeToBattleAttack() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    if (!mIsInCameraView && mOutScreenAttackCount < *mOutScreenAttackNum_s) {
        calcRandomSideOutScreenAttackOffset(&mOutScreenAttackOffset);

        sead::Vector3f pos = *getEnemyTargetCenterPos(mActor) + mOutScreenAttackOffset;
        const sead::Vector3f* vel = getEnemyTargetVelocity(mActor);

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        pack.addVec3(*vel, "TargetVel", -1);

        const char* attack_name = nullptr;
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), mVacuumPartsKey_s);
        if (link.hasProc()) {
            attack_name = "画面外吐き出し攻撃";
        } else {
            auto& shoot_link =
                ksys::act::getActorPartsActor(enemy->getPartsActorList(), mShootActorKey_s);
            if (shoot_link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&shoot_link, &accessor);
                if (accessor.isStateSleep())
                    attack_name = "画面外攻撃";
            }
        }

        if (attack_name) {
            changeChild(attack_name, &pack);
            ++mOutScreenAttackCount;
        } else if (!isCurrentChild("戦闘準備")) {
            changeToBattlePrepare();
        }
    } else {
        const sead::Vector3f* target_pos = getEnemyTargetCenterPos(mActor);
        const sead::Vector3f* vel = getEnemyTargetVelocity(mActor);

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*target_pos, "TargetPos", -1);
        pack.addVec3(*vel, "TargetVel", -1);

        const char* attack_name = nullptr;
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), mVacuumPartsKey_s);
        if (link.hasProc()) {
            attack_name = "吐き出し攻撃";
        } else {
            auto& shoot_link =
                ksys::act::getActorPartsActor(enemy->getPartsActorList(), mShootActorKey_s);
            if (shoot_link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&shoot_link, &accessor);
                if (accessor.isStateSleep())
                    attack_name = "戦闘攻撃";
            }
        }

        if (attack_name) {
            changeChild(attack_name, &pack);
        } else if (!isCurrentChild("戦闘準備")) {
            changeToBattlePrepare();
        }
    }
}

bool OctarockBattle::isOutOfCameraView() {
    if (*mIsHideMode_s)
        return true;

    return ShootingEnemyBattle::isOutOfCameraView();
}

}  // namespace uking::ai
