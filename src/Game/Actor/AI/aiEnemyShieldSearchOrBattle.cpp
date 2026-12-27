#include "Game/Actor/AI/aiEnemyShieldSearchOrBattle.h"

#include "Game/Actor/AI/aiIsEnemyPickableWeaponActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: Clang reorders the parameter pointer clears and computes the shield link
// address earlier, before calling its constructor.
EnemyShieldSearchOrBattle::EnemyShieldSearchOrBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyShieldSearchOrBattle::~EnemyShieldSearchOrBattle() = default;

bool EnemyShieldSearchOrBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: Clang reuses the pre-RTTI null check for the unchanged weapon pointer and
// branches directly on the type result. The link and parameter keys use different stack slots.
void EnemyShieldSearchOrBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mCanSearchShield =
        uking::act::isStalLeftArmActorPresent(mActor) &&
        (*mNoShieldEquipWpIdx_s < 0 || !getEquippedWeaponByIdx(mActor, *mNoShieldEquipWpIdx_s));
    mShieldLink.reset();

    if (!mCanSearchShield) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("通常", &pack);
        return;
    }

    ksys::act::BaseProcLink slot;
    if (!getUsableSlotWeapon(&slot)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("通常", &pack);
        return;
    }

    auto* actor = mActor;
    auto* target = getEnemyTargetLink(actor);
    if (!target || !target->hasProc() ||
        !uking::act::isActorWithinDistOfLink(actor, target, *mNoShieldSearchDist_s)) {
        auto* shield = sead::DynamicCast<uking::act::Weapon>(slot.getProc(nullptr, nullptr));
        if (shield && uking::act::isActorWithinDistOfActor(mActor, shield, *mSearchShieldDist_s)) {
            mShieldLink = slot;
            changeToPickUpShield();
            return;
        }
    }

    if (searchShieldItem(false)) {
        changeToPickUpShield();
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("通常", &pack);
    }
}

void EnemyShieldSearchOrBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyShieldSearchOrBattle::loadParams_() {
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mNoShieldTargetNearDist_s, "NoShieldTargetNearDist");
    getStaticParam(&mShieldReachDist_s, "ShieldReachDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
}

bool EnemyShieldSearchOrBattle::getUsableSlotWeapon(ksys::act::BaseProcLink* out) const {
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

void EnemyShieldSearchOrBattle::changeToPickUpShield() {
    ksys::act::ai::InlineParamPack pack;
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mShieldLink.getProc(nullptr, nullptr));
    pack.acquireActor(weapon, "TargetWeapon", -1);
    changeChild("盾拾い", &pack);
}

// NON_MATCHING: Clang loads the 16-bit equipment mask earlier. The helper masks the shift
// count explicitly and the zero-extended mask makes the final 16-bit truncation redundant.
bool EnemyShieldSearchOrBattle::searchShieldItem(bool check_reachability) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    mShieldLink.reset();
    IsEnemyPickableWeaponActorFilter filter;
    // Start in the instance pool, then continue at the same filter index in the sight pool.
    for (auto* source = awareness->getSourcePool().getNextSource(&filter); source;
         source = awareness->mSightSensor ?
                      awareness->mSightSensor->getSourcePool().getNextSource(&filter) :
                      nullptr) {
        auto& link = source->getTargetLink();
        auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
        auto* weapon = sead::DynamicCast<uking::act::Weapon>(actor);
        constexpr s32 Shield = 4;
        if (!weapon || weapon->mWeaponType != Shield ||
            !uking::act::isActorWithinDistOfActor(mActor, weapon, *mSearchShieldDist_s) ||
            weapon->isBurning())
            continue;

        if (check_reachability &&
            !uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &source->getLastPos(),
                                                                    nullptr, -1) &&
            source->getDistance() > *mShieldReachDist_s)
            continue;

        if (auto* owner = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            ksys::act::ActorLinkConstDataAccess shield;
            ksys::act::acquireActor(&link, &shield);
            sead::Vector3f pos;
            shield.getActorMtx().getTranslation(pos);
            const auto from = owner->getMtx().getTranslation();
            if (!uking::act::isSegmentAwayFromPosAndEnemyThreats(owner, pos, from, *mTargetPos_d,
                                                                 *mNoShieldTargetNearDist_s))
                continue;
        }
        if (enemy->canEquipWeaponType(weapon->mWeaponType) &&
            !static_cast<ksys::act::WeaponBase*>(weapon)->hasParentActor())
            mShieldLink.acquire(weapon, false);
    }
    return mShieldLink.hasProc();
}

}  // namespace uking::ai
