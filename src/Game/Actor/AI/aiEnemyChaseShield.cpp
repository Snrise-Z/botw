#include "Game/Actor/AI/aiEnemyChaseShield.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyChaseShield::EnemyChaseShield(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyChaseShield::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

void EnemyChaseShield::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyChaseShield::loadParams_() {
    getDynamicParam(&mTargetWeapon_d, "TargetWeapon");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mTurnAng_s, "TurnAng");
    getStaticParam(&mShieldReachDist_s, "ShieldReachDist");
}

void EnemyChaseShield::getShieldOrTargetPos(sead::Vector3f* out) const {
    auto* link = mTargetWeapon_d;
    if (link && link->hasProc()) {
        ksys::act::ActorLinkConstDataAccess shield;
        ksys::act::acquireActor(link, &shield);
        shield.getActorMtx().getTranslation(*out);
    } else {
        *out = *getEnemyTargetPos(mActor);
    }
}

// NON_MATCHING: Clang places the position and the inlined shield accessor in different stack
// slots and reuses the accessor slot for the parameter key.
void EnemyChaseShield::changeToRotateChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getShieldOrTargetPos(&pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: The explicit five-bit mask keeps the bit shift defined. The original relies
// on the shift itself to use the low five bits; the link index is not masked.
void EnemyChaseShield::releaseShieldSlotAndFail() {
    setFailed();
    const s32 slot = *mEquipItemSearchIdx_s;
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        enemy->getWeaponSlotLink(slot).reset();
        // Only the bit index wraps; an out-of-range link index selects slot zero.
        enemy->resetEquippedWeaponSlotMaybe(slot & 31);
    }
}

// NON_MATCHING: Clang uses different stack slots for the line-of-sight position, the shield
// accessors and the TargetPos argument. Both accessors expire before changing children.
void EnemyChaseShield::changeToChase() {
    bool reachable = false;
    auto* link = mTargetWeapon_d;
    if (link && link->hasProc()) {
        sead::Vector3f pos;
        ksys::act::ActorLinkConstDataAccess shield;
        ksys::act::acquireActor(link, &shield);
        shield.getActorMtx().getTranslation(pos);
        reachable =
            uking::act::checkNavMeshLineOfSightFromActorToTarget(mActor, &pos, nullptr, 3.0f);
    }
    if (!reachable)
        setNavGoalToShieldPos();

    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getShieldOrTargetPos(&pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("追跡", &pack);
}

void EnemyChaseShield::changeToAcquireChild() {
    ksys::act::ai::InlineParamPack pack;
    auto* link = mTargetWeapon_d;
    if (link && link->hasProc()) {
        sead::Vector3f pos;
        ksys::act::ActorLinkConstDataAccess shield;
        ksys::act::acquireActor(link, &shield);
        shield.getActorMtx().getTranslation(pos);
        pack.addVec3(pos, "TargetPos", -1);
        pack.addActor(*mTargetWeapon_d, "TargetWeapon", -1);
    } else {
        pack.addVec3(sead::Vector3f::zero, "TargetPos", -1);
        pack.addActor(ksys::act::getDummyBaseProcLink(), "TargetWeapon", -1);
    }
    changeChild("取得", &pack);
}

void EnemyChaseShield::changeToNaviChaseChild() {
    if (mSearchControl)
        mSearchControl->setState(-1);
    sead::Vector3f pos;
    getShieldOrTargetPos(&pos);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("ナビ追跡", &pack);
}

void EnemyChaseShield::setNavGoalToShieldPos() {
    auto* link = mTargetWeapon_d;
    if (!link || !link->hasProc())
        return;

    sead::Vector3f pos;
    ksys::act::ActorLinkConstDataAccess shield;
    ksys::act::acquireActor(link, &shield);
    shield.getActorMtx().getTranslation(pos);
    if (!mSearchControl)
        return;

    mSearchControl->setState(-1);
    if (auto* impl = mSearchControl->getImpl()) {
        impl->resetSearchResult();
        auto* control = mSearchControl;
        if (auto* character = control->getImpl()) {
            character->setGoalPos(pos);
            control->setState(0);
        }
    }
}

}  // namespace uking::ai
