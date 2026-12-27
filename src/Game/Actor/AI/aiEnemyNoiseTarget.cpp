#include "Game/Actor/AI/aiEnemyNoiseTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoiseTarget::EnemyNoiseTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoiseTarget::~EnemyNoiseTarget() = default;

bool EnemyNoiseTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNoiseTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

bool EnemyNoiseTarget::isEnemyUnarmed() {
    if (*mNoShieldEquipWpIdx_s >= 0 && getEquippedWeaponByIdx(mActor, *mNoShieldEquipWpIdx_s))
        return false;

    constexpr s32 Sword = 0;
    constexpr s32 Shield = 4;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy || !enemy->canEquipWeaponType(Shield))
        return false;
    return getEquippedWeaponTypeBySlot(mActor, *mWeaponIdx_s) == Sword &&
           findShieldSlotIndex(mActor) < 0;
}

void EnemyNoiseTarget::changeToPickUpShield() {
    ksys::act::ai::InlineParamPack pack;
    auto* shield = sead::DynamicCast<ksys::act::Actor>(mShieldLink.getProc(nullptr, nullptr));
    pack.acquireActor(shield, "TargetWeapon", -1);
    changeChild("盾拾い", &pack);
}

// NON_MATCHING: Clang orders states 1 and 2 differently and folds the duplicate result-position
// eligibility tests on either side of the child check. The two locked reads still occur in order.
bool EnemyNoiseTarget::updateNavSearchAndCheckUnreachable() {
    auto* nav = mActor->getNavMeshCharacter();
    if (nav && (nav->getNavMeshInfo() & 0xffff) == 0x17) {
        if (auto* control = getEnemyNavSearchControl(mActor)) {
            control->setState(-1);
            control->clearJumpState();
        }
        return false;
    }

    auto* actor = mActor;
    auto* control = getEnemyNavSearchControl(actor);
    if (!actor || !control)
        return false;

    const auto clearResult = [control] {
        control->setState(-1);
        if (auto* impl = control->getImpl())
            impl->resetSearchResult();
    };
    switch (control->getState()) {
    case 0:
        return false;
    case 2:
        clearResult();
        return false;
    case 1: {
        // Both branches of the original child check probe the same two positions. Only a
        // complete pair of reads enables the path length check, not the coordinates themselves.
        isCurrentChild("到達不能");
        sead::Vector3f result, goal;
        if (control->getSearchResultPos(&result) && control->getSearchGoalPos(&goal) &&
            *mTooFarPathDist_s > 0.0f) {
            auto* character = mActor->getNavMeshCharacter();
            if (character && character->getSearchResultValue() >= *mTooFarPathDist_s) {
                clearResult();
                return false;
            }
        }
        return true;
    }
    default: {
        const auto* target = getEnemyTargetPos(actor);
        if (auto* impl = control->getImpl()) {
            impl->setGoalPos(*target);
            control->setState(0);
        }
        return false;
    }
    }
}

void EnemyNoiseTarget::leave_() {
    if (auto* control = getEnemyNavSearchControl(mActor)) {
        control->setState(-1);
        control->clearJumpState();
    }
}

void EnemyNoiseTarget::loadParams_() {
    getStaticParam(&mLostTime_s, "LostTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mUnReachableToRepathDist_s, "UnReachableToRepathDist");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
    getStaticParam(&mTooFarPathDist_s, "TooFarPathDist");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

}  // namespace uking::ai
