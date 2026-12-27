#include "Game/Actor/AI/aiMoveToCameraFrontXZ.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadSphere.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/seadVectorUtil.h"
#include "gsys/gsysModel.h"

namespace uking::ai {

MoveToCameraFrontXZ::MoveToCameraFrontXZ(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MoveToCameraFrontXZ::~MoveToCameraFrontXZ() = default;

bool MoveToCameraFrontXZ::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MoveToCameraFrontXZ::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

// NON_MATCHING: the compiler shares normalization between the camera and actor paths, reuses
// the rotated direction's stack slot, and selects hit pointers before copying the result.
bool MoveToCameraFrontXZ::calcFrontTargetPos(sead::Vector3f* out) const {
    sead::Vector3f dir;
    if (isEnemyTargetPlayer(getActor()))
        cam::getCameraLookVectorMaybe(&dir);
    else
        dir = getEnemyTargetMtx(getActor())->getBase(2);
    dir.y = 0.0f;
    dir.normalize();

    const auto& pos = *getEnemyTargetPos(getActor());
    const auto desired = pos + dir * *mDistFromPlayer_s;
    f32 start_offset = -1.0f;
    if (*mAddLineCheckNavRadius_s > 0.0f)
        start_offset = act::getNavMeshAgentRadius(getActor()) + *mAddLineCheckNavRadius_s;

    const auto check_line = [&](const sead::Vector3f& direction, sead::Vector3f* hit) {
        return act::checkNavMeshLineOfSightAlongDirBeyondAgentRadiusMaybe(
            *mDistFromPlayer_s, -1.0f, -1.0f, start_offset, getActor(), pos, direction, hit, 1);
    };
    const auto distance_sq = [&](const sead::Vector3f& hit) {
        return sead::Vector2f(pos.x - hit.x, pos.z - hit.z).squaredLength();
    };

    sead::Vector3f front;
    if (check_line(dir, &front)) {
        *out = desired;
        return true;
    }
    const f32 front_dist = distance_sq(front);
    if (front_dist <= sead::Mathf::epsilon()) {
        *out = front;
        return false;
    }
    const f32 min_dist = sead::Mathf::square(*mMinDistFromPlayer_s);
    if (!(front_dist <= min_dist)) {
        *out = front;
        return true;
    }

    // Both attempts start from the original direction and use the same positive angle.
    const auto check_rotated = [&](sead::Vector3f* hit, f32* dist) {
        auto rotated = dir;
        sead::rotateY(&rotated, sead::Mathf::deg2rad(30.0f));
        bool reachable = check_line(rotated, hit);
        *dist = distance_sq(*hit);
        reachable &= *dist > min_dist;
        return reachable;
    };
    sead::Vector3f first, second;
    f32 first_dist, second_dist;
    const bool first_ok = check_rotated(&first, &first_dist);
    const bool second_ok = check_rotated(&second, &second_dist);
    if (first_ok && second_ok) {
        *out = first_dist >= second_dist ? first : second;
        return true;
    }
    if (first_ok || second_ok) {
        *out = first_ok ? first : second;
        return true;
    }

    auto previous_dir = mTargetPos - pos;
    previous_dir.y = 0.0f;
    previous_dir.normalize();
    sead::Vector3f previous;
    if (check_line(previous_dir, &previous) || distance_sq(previous) > min_dist) {
        *out = previous;
        return true;
    }

    // Keep the farthest of the three forward hits even when none was reachable.
    if (front_dist >= first_dist)
        *out = front_dist >= second_dist ? front : second;
    else
        *out = first_dist >= second_dist ? first : second;
    return false;
}

void MoveToCameraFrontXZ::changeToPlayerAvoidMove(const sead::Vector3f& pos,
                                                  const sead::Vector3f& target) {
    sead::Vector3f avoid_pos;
    calcPlayerAvoidPos(&avoid_pos, pos, target);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(avoid_pos, "TargetPos", -1);
    changeChild("プレイヤー回避移動", &params);
}

// NON_MATCHING: the compiler interleaves the three rows of the sphere center transform and
// stores the first two coordinates together instead of completing one row at a time.
bool MoveToCameraFrontXZ::isModelOffsetPosVisible() const {
    const auto* model = getActor()->getModel();
    if (!model)
        return false;
    sead::Sphere<sead::Vector3f> sphere(sead::Vector3f::zero, 0.0f);
    model->getBoundSphere(&sphere);
    const auto pos = getActor()->getMtx() * sphere.getCenter();
    return visibilityCheckMaybe(pos, sphere.getRadius());
}

void MoveToCameraFrontXZ::calcPlayerAvoidPos(sead::Vector3f* out, const sead::Vector3f& pos,
                                             const sead::Vector3f& target) const {
    const auto& player = *getEnemyTargetPos(getActor());
    auto dir = target;
    dir -= player;
    dir.normalize();
    auto relative_pos = pos;
    relative_pos -= player;
    sead::Vector3f offset;
    ksys::util::projectOnPlane(&offset, relative_pos, dir);
    offset.normalize();
    out->setScaleAdd(*mAvoidPlayerDist_s, offset, player);
}

void MoveToCameraFrontXZ::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoveToCameraFrontXZ::loadParams_() {
    getStaticParam(&mReverseTimer_s, "ReverseTimer");
    getStaticParam(&mReverseCount_s, "ReverseCount");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDistFromPlayer_s, "DistFromPlayer");
    getStaticParam(&mMinDistFromPlayer_s, "MinDistFromPlayer");
    getStaticParam(&mAvoidPlayerDist_s, "AvoidPlayerDist");
    getStaticParam(&mAddLineCheckNavRadius_s, "AddLineCheckNavRadius");
    getStaticParam(&mReachableRadius_s, "ReachableRadius");
    getStaticParam(&mIsSuccessByLineReachable_s, "IsSuccessByLineReachable");
}

}  // namespace uking::ai
