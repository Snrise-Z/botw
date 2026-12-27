#include "Game/Actor/AI/aiEnemySearchShieldItemFindPlayer.h"

#include "Game/Actor/AI/aiIsEnemyPickableWeaponActorFilter.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: the parameter pointer clears are scheduled in a different order before the
// two actor links are constructed.
EnemySearchShieldItemFindPlayer::EnemySearchShieldItemFindPlayer(const InitArg& arg)
    : LandHumEnemyFindPlayer(arg) {}

EnemySearchShieldItemFindPlayer::~EnemySearchShieldItemFindPlayer() = default;

bool EnemySearchShieldItemFindPlayer::init_(sead::Heap* heap) {
    return LandHumEnemyFindPlayer::init_(heap);
}

void EnemySearchShieldItemFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    LandHumEnemyFindPlayer::enter_(params);
}

bool EnemySearchShieldItemFindPlayer::getUsableSlotWeapon(ksys::act::BaseProcLink* out) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy || enemy->isWeaponSlotTakenByPlayerMaybe(*mShieldIdx_s) ||
        enemy->isWeaponSlotLostMaybe(*mShieldIdx_s))
        return false;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(
        enemy->getWeaponSlotLink(*mShieldIdx_s).getProc(nullptr, nullptr));
    if (!sead::DynamicCast<uking::act::Weapon>(weapon) || weapon->isBurning())
        return false;
    if (out)
        *out = enemy->getWeaponSlotLink(*mShieldIdx_s);
    return true;
}

void EnemySearchShieldItemFindPlayer::changeToPickUpShield() {
    ksys::act::ai::InlineParamPack pack;
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mShieldLink.getProc(nullptr, nullptr));
    pack.acquireActor(weapon, "TargetWeapon", -1);
    changeChild("盾拾い", &pack);
}

// NON_MATCHING: canEquipWeaponType loads the 16-bit equipment mask earlier and masks the
// shift count explicitly. The original truncates the result of the mask test instead.
bool EnemySearchShieldItemFindPlayer::searchShield() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    mShieldLink.reset();
    IsEnemyPickableWeaponActorFilter filter;
    auto& pool = awareness->getSourcePool();
    while (auto* source = pool.getNextSource(&filter)) {
        auto* actor =
            sead::DynamicCast<ksys::act::Actor>(source->getTargetLink().getProc(nullptr, nullptr));
        auto* weapon = sead::DynamicCast<uking::act::Weapon>(actor);
        constexpr s32 Shield = 4;
        if (!weapon || weapon->mWeaponType != Shield || weapon->isBurning())
            continue;
        if (!uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &source->getLastPos(),
                                                                    nullptr, -1))
            continue;
        if (enemy->canEquipWeaponType(weapon->mWeaponType) &&
            !static_cast<ksys::act::WeaponBase*>(weapon)->hasParentActor())
            mShieldLink.acquire(weapon, false);
    }
    return mShieldLink.hasProc();
}

void EnemySearchShieldItemFindPlayer::leave_() {
    LandHumEnemyFindPlayer::leave_();
}

void EnemySearchShieldItemFindPlayer::loadParams_() {
    LandHumEnemyFindPlayer::loadParams_();
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mItemChasealeRot_s, "ItemChasealeRot");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
}

}  // namespace uking::ai
