#include "Game/Actor/AI/aiGiantNavMoveTarget.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

GiantNavMoveTarget::GiantNavMoveTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GiantNavMoveTarget::~GiantNavMoveTarget() = default;

bool GiantNavMoveTarget::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

// NON_MATCHING: The state byte is still read under the lock, but the compiler groups states
// 4 and 5 after releasing the lock rather than before it.
void GiantNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mSearchControl = getEnemyNavSearchControl(mActor);
    if (!mSearchControl) {
        changeToLookAroundChild();
        setFailed();
        return;
    }

    if (auto* nav = mActor->getNavMeshCharacter()) {
        const u8 state = nav->getState() | 1;
        if (state == 5)
            nav->setGoalPosFlag();
    }
    if (auto* nav = mSearchControl->getImpl())
        nav->setGoalDistanceTolerance(nav->getSearchRadius() * nav->getSearchRadiusScale());
    startMove();
}

void GiantNavMoveTarget::changeToLookAroundChild() {
    changeChild("見まわす", nullptr);
}

void GiantNavMoveTarget::changeToGoStraight() {
    if (mSearchControl->getState() != -1) {
        mSearchControl->setState(-1);
        if (auto* nav = mSearchControl->getImpl())
            nav->resetSearchResult();
    }
    mRepathTimer.reset(*mRepathTime_s);
    const auto* target = mTargetPos_d;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*target, "TargetPos", -1);
    changeChild("直進", &pack);
}

inline f32 GiantNavMoveTarget::getReachDist() const {
    const f32 range = act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    return (range <= 0.0f ? 0.0f : range) + *mReachTargetArea_s;
}

// NON_MATCHING: The nonnegative range uses a comparison and selection rather than a maximum.
// Both goal choices share the check for a search implementation here.
void GiantNavMoveTarget::updateGoalPos() {
    mRepathTimer.reset(*mRepathTime_s);
    sead::Vector3f pos;
    bool found = false;
    if (auto* nav = mActor->getNavMeshCharacter()) {
        auto face = nav->queryNearestPosition(&pos, *mTargetPos_d, getReachDist());
        found = face.isValid();
    }

    auto* control = mSearchControl;
    if (auto* impl = control->getImpl()) {
        impl->setGoalPos(found ? pos : *mTargetPos_d);
        control->setState(0);
    }
}

// NON_MATCHING: The nonnegative range uses a comparison and selection rather than a maximum.
// The compiler tests the two search states in the opposite order and shares the success return.
bool GiantNavMoveTarget::tryChangeToMove() {
    if (act::checkNavMeshLineOfSightToTarget(mActor, mTargetPos_d, nullptr, -1, getReachDist())) {
        changeToGoStraight();
        return true;
    }

    if (mSearchControl->getState() == -1) {
        updateGoalPos();
    } else if (mSearchControl->getState() == 1) {
        mRepathTimer.reset(*mRepathTime_s);
        const auto target = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target, "TargetPos", -1);
        changeChild("移動", &pack);
        return true;
    }
    return false;
}

void GiantNavMoveTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantNavMoveTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GiantNavMoveTarget::FaceCentroidCallback::invoke(void* face) {
    const s32 type = ksys::phys::getNavMeshFaceType(face);
    if (type == 5 || type == 10)
        return false;

    auto* character = mCharacter;
    if (character->mFaceFilter) {
        if (!character->mFaceFilter->checkFace(character, type, false, nullptr))
            return false;
    } else {
        const f32 value = ksys::phys::getNavMeshFaceValueMaybe(character->mCharacterType, type);
        if (sead::Mathf::abs(value) > std::numeric_limits<f32>::max())
            return false;
    }

    if (mOutPos)
        ksys::phys::getNavMeshFaceCentroid(face, mOutPos);
    return true;
}

}  // namespace uking::ai
