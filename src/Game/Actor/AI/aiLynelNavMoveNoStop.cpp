#include "Game/Actor/AI/aiLynelNavMoveNoStop.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LynelNavMoveNoStop::LynelNavMoveNoStop(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelNavMoveNoStop::~LynelNavMoveNoStop() = default;

bool LynelNavMoveNoStop::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelNavMoveNoStop::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* as_list = mActor->getASList())
        as_list->setObjectValue(9, 0, 0.0f);
    if (auto* nav = mActor->getNavMeshCharacter())
        nav->setGoalDistanceTolerance(nav->getSearchRadius() * nav->getSearchRadiusScale());
    startMove();
}

void LynelNavMoveNoStop::leave_() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* control = enemy->getNavSearchControl())
            control->setState(-1);
    }
}

void LynelNavMoveNoStop::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LynelNavMoveNoStop::setGoalFromParams() {
    if (auto* nav = mActor->getNavMeshCharacter()) {
        nav->setGoalPos(*mTargetPos_d);
        mRepathTimer.reset(*mRepathTime_s);
    }
}

void LynelNavMoveNoStop::changeToGoStraight() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("直進", &pack);
}

void LynelNavMoveNoStop::changeToMove() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: The negated gravity vector gets a separate stack slot instead of reusing the
// gravity output until the normalized up vector is passed to both projections.
bool LynelNavMoveNoStop::isFacingMoveDir() const {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, mActor);
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Vector3f forward;
    mActor->getMtx().getBase(forward, 2);
    ksys::util::projectOnPlane(&forward, forward, up);
    forward.normalize();

    auto dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    return forward.dot(dir) >= 0.70710677f;
}

void LynelNavMoveNoStop::refreshNavGoalOnInterval() {
    if (*mRepathTime_s > 0.0f) {
        mRepathTimer.update();
        if (mRepathTimer.value <= sead::Mathf::epsilon())
            setGoalFromParams();
    }
}

void LynelNavMoveNoStop::resetNavSearch() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* control = enemy->getNavSearchControl()) {
            if (auto* nav = control->getImpl())
                nav->resetSearchResult();
            control->setState(-1);
            return;
        }
    }
    if (auto* nav = mActor->getNavMeshCharacter())
        nav->resetSearchResult();
}

bool LynelNavMoveNoStop::hasNavPath() const {
    auto* nav = mActor->getNavMeshCharacter();
    return nav && nav->getState() == 1;
}

bool LynelNavMoveNoStop::hasNavSearchFailed() const {
    auto* nav = mActor->getNavMeshCharacter();
    return !nav || nav->getState() == 3;
}

void LynelNavMoveNoStop::updateChildTargetPos() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

inline bool LynelNavMoveNoStop::isTargetWithinReach() const {
    const f32 distance = (mActor->getMtx().getTranslation() - *mTargetPos_d).length();
    return distance <= *mReachTargetArea_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

void LynelNavMoveNoStop::startMove() {
    resetNavSearch();
    setGoalFromParams();
    changeToGoStraight();
}

void LynelNavMoveNoStop::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isTargetWithinReach()) {
            resetNavSearch();
            setFinished();
            return;
        }

        if (!canStop()) {
            sead::Vector3f forward;
            mActor->getMtx().getBase(forward, 2);
            if (act::checkNavMeshLineOfSightAlongDir(5.0f, mActor, forward, nullptr, 1, nullptr)) {
                resetNavSearch();
                setFailed();
                return;
            }
        }
        if (isCurrentChild("直進")) {
            if (hasNavPath()) {
                changeToMove();
                return;
            }
        } else if (act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, mTargetPos_d, nullptr,
                                                                   -1)) {
            changeToGoStraight();
            return;
        }
        resetNavSearch();
        setFailed();
        return;
    }

    if (child->isChangeable()) {
        if (isTargetWithinReach()) {
            resetNavSearch();
            setFinished();
            return;
        }

        const bool straight = isCurrentChild("直進");
        const bool visible =
            act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, mTargetPos_d, nullptr, -1);
        if (straight) {
            if (!visible && hasNavPath()) {
                changeToMove();
                return;
            }
        } else if (visible && isFacingMoveDir()) {
            changeToGoStraight();
            return;
        }
        if (!visible && hasNavSearchFailed()) {
            setFailed();
            return;
        }
    }
    refreshNavGoalOnInterval();
    updateChildTargetPos();
}

bool LynelNavMoveNoStop::canStop() const {
    return false;
}

}  // namespace uking::ai
