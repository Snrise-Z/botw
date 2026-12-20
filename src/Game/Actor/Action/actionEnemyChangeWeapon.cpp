#include "Game/Actor/Action/actionEnemyChangeWeapon.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

EnemyChangeWeapon::EnemyChangeWeapon(const InitArg& arg) : ksys::act::ai::Action(arg) {
    mMoveTriggers[0].init();
    mMoveTriggers[1].init();
    mWeaponSlotIndex = -1;
    mEquipIndex = -1;
    mState = State::None;
}

EnemyChangeWeapon::~EnemyChangeWeapon() = default;

bool EnemyChangeWeapon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EnemyChangeWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    mEquipIndex = *mEquipWeaponBufIndex_a;
    mState = State::ReleaseCurrentWeapon;
}

// NON_MATCHING: codegen only. This build materializes the dynamic cast's null check as an extra
// branch; the action's actor is always an enemy, so the calls, conditions and values stored are
// identical.
void EnemyChangeWeapon::leave_() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    if (!enemy->getWeapons()->getEquippedWeapon(0)) {
        const s32 index = mEquipIndex;
        if (index != -1) {
            auto* link = &enemy->getWeaponSlotLink(index);
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(link, &accessor))
                accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }
}

void EnemyChangeWeapon::loadParams_() {
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

void EnemyChangeWeapon::calc_() {
    if (!isFinished() && !isFailed()) {
        switch (mState) {
        case State::ReleaseCurrentWeapon:
            calcReleaseCurrentWeapon();
            break;
        case State::SwapWeaponActors:
            calcSwapWeaponActors();
            break;
        case State::EquipNewWeapon:
            calcEquipNewWeapon();
            break;
        default:
            break;
        }
    }

    holdWeaponInPlaceMaybe(mWeaponSlotIndex);
    holdWeaponInPlaceMaybe(mEquipIndex);
}

// NON_MATCHING: codegen only. This build materializes the dynamic cast's null check as an extra
// branch and tests the two operands of the "drop or finish" condition in a different order; the
// calls, conditions and values stored are identical.
void EnemyChangeWeapon::calcReleaseCurrentWeapon() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(
        enemy->getWeapons()->getProcLink(0).getProc(nullptr, nullptr));

    if (!weapon) {
        mWeaponSlotIndex = -1;
    } else {
        if (!weapon->isCalc())
            return;
        if (weapon->mState != 0xff)
            return;
        if (weapon->mDamageCalcDelegatedToParent)
            return;
    }

    s32 slot = -1;
    if (enemy->getWeaponSlotLink(0).hasProcById(weapon))
        slot = 0;
    else if (enemy->getWeaponSlotLink(1).hasProcById(weapon))
        slot = 1;

    mWeaponSlotIndex = slot;
    if (mEquipIndex == slot) {
        setFinished();
        mState = State::None;
        return;
    }

    if (static_cast<u32>(mEquipIndex) > 1 || slot != -1) {
        if (enemy->getWeapons()->getEquippedWeapon(0))
            enemy->requestPorchDrop(0, sead::Vector3f::zero, nullptr);
    }
    mState = State::SwapWeaponActors;
}

void EnemyChangeWeapon::calcSwapWeaponActors() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    if (mWeaponSlotIndex != -1) {
        auto* link = &enemy->getWeaponSlotLink(mWeaponSlotIndex);
        auto* weapon = sead::DynamicCast<uking::act::Weapon>(link->getProc(nullptr, nullptr));
        if (weapon) {
            if (weapon->isParentEqualToById(mActor))
                return;
            weapon->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    if (static_cast<u32>(mEquipIndex) < 2) {
        auto* link = &enemy->getWeaponSlotLink(mEquipIndex);
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(link, &accessor)) {
            sead::Matrix34f mtx;
            mtx.makeIdentity();
            mtx.setTranslation(sead::Vector3f::zero);
            accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
        }
        mState = State::EquipNewWeapon;
    } else {
        mWeaponSlotIndex = mEquipIndex;
        setFinished();
        mState = State::None;
    }
}

void EnemyChangeWeapon::calcEquipNewWeapon() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);

    const s32 index = mEquipIndex;
    auto* link = &enemy->getWeaponSlotLink(index);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return;

    if (!accessor.isStateCalc())
        return;

    // The original evaluates the dynamic cast twice; the first result is unused.
    sead::DynamicCast<uking::act::Weapon>(link->getProc(nullptr, nullptr));
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(link->getProc(nullptr, nullptr));
    if (enemy->act::CombatActor::equipWeapon(0, weapon, false, false)) {
        if (auto* equipped = enemy->getWeapons()->getEquippedWeapon(0)) {
            equipped->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
            equipped->getXLink()->setMask(1);
            setFinished();
            mState = State::None;
        }
    }
}

void EnemyChangeWeapon::holdWeaponInPlaceMaybe(s32 index) {
    if (index == -1)
        return;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    auto* link = &enemy->getWeaponSlotLink(index);
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(link->getProc(nullptr, nullptr));
    if (!weapon)
        return;
    if (weapon->isSleep())
        return;
    if (weapon->isParentEqualToById(mActor))
        return;

    ksys::phys::RigidBody* body = weapon->getMainBody();
    if (!body)
        return;

    sead::Vector3f linear_velocity;
    sead::Vector3f velocity;
    body->getLinearVelocity(&linear_velocity);
    body->computeLinearVelocity(&velocity, sead::Vector3f::zero,
                                ksys::phys::TakeAngularVelocityIntoAccount(false));
    velocity -= linear_velocity;
    velocity *= body->getMass();

    auto& trigger = mMoveTriggers[static_cast<u32>(index) < 2 ? index : 0];
    trigger.set(0, velocity, nullptr, false);
    trigger.sendMessage(mActor, weapon, false);
}

}  // namespace uking::action
