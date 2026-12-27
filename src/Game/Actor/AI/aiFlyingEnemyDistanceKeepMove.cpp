#include "Game/Actor/AI/aiFlyingEnemyDistanceKeepMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

FlyingEnemyDistanceKeepMove::FlyingEnemyDistanceKeepMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

FlyingEnemyDistanceKeepMove::~FlyingEnemyDistanceKeepMove() = default;

bool FlyingEnemyDistanceKeepMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void FlyingEnemyDistanceKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f target;
    calcTargetPosWithHeightOffset(&target);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("待機", &pack);
}

void FlyingEnemyDistanceKeepMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FlyingEnemyDistanceKeepMove::loadParams_() {
    getStaticParam(&mLostDistance_s, "LostDistance");
    getStaticParam(&mAngleRange_s, "AngleRange");
    getStaticParam(&mSpaceDistance_s, "SpaceDistance");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mBaseHeight_s, "BaseHeight");
    getStaticParam(&mLowHeight_s, "LowHeight");
    getStaticParam(&mHighHeight_s, "HighHeight");
}

// NON_MATCHING: The inline parameter pack uses different stack slots, and the two height
// comparisons have their operands and corresponding conditions reversed.
bool FlyingEnemyDistanceKeepMove::changeToMoveOrAdjustChild() {
    auto get_horizontal_distance = [this] {
        sead::Vector3f target;
        calcTargetPosWithHeightOffset(&target);
        const auto diff = mActor->getMtx().getTranslation() - target;
        return sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
    };

    if (get_horizontal_distance() > *mBaseDist_s + *mFarDist_s) {
        sead::Vector3f target;
        calcTargetPosWithHeightOffset(&target);
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target, "TargetPos", -1);
        changeChild("移動", &pack);
    } else if (get_horizontal_distance() < *mBaseDist_s + *mNearDist_s) {
        changeToAdjustPosition();
    } else if (!isWithinAngleRange()) {
        sead::Vector3f keep_pos;
        calcKeepPos(&keep_pos);
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(keep_pos, "TargetPos", -1);
        changeChild("位置調整", &pack);
    } else if (mActor->getMtx().getTranslation().y <
               getEnemyTargetPos(mActor)->y + *mBaseHeight_s + *mLowHeight_s) {
        sead::Vector3f offset;
        if (calcAwarenessAvoidOffset(&offset, *mSpaceDistance_s) && !(offset.y >= 0.0f))
            return false;
        changeToAscend();
    } else if (mActor->getMtx().getTranslation().y >
               getEnemyTargetPos(mActor)->y + *mBaseHeight_s + *mHighHeight_s) {
        sead::Vector3f offset;
        if (calcAwarenessAvoidOffset(&offset, *mSpaceDistance_s) && !(offset.y <= 0.0f))
            return false;
        changeToDescend();
    } else {
        return false;
    }
    return true;
}

bool FlyingEnemyDistanceKeepMove::changeToAscend() {
    sead::Vector3f target;
    calcTargetPosWithHeightOffset(&target);
    auto pos = mActor->getMtx().getTranslation();
    pos.y = target.y;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("上昇", &pack);
    return true;
}

bool FlyingEnemyDistanceKeepMove::changeToDescend() {
    sead::Vector3f target;
    calcTargetPosWithHeightOffset(&target);
    auto pos = mActor->getMtx().getTranslation();
    pos.y = target.y;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("下降", &pack);
    return true;
}

// NON_MATCHING: The normalized direction stays in registers instead of being spilled before
// scaling it to the base distance and adding the actor's position.
bool FlyingEnemyDistanceKeepMove::changeToAdjustPosition() {
    sead::Vector3f target;
    calcTargetPosWithHeightOffset(&target);
    const auto actor_pos = mActor->getMtx().getTranslation();
    auto dir = actor_pos - target;
    dir.y = 0.0f;
    dir.normalize();
    const auto pos = actor_pos + dir * *mBaseDist_s;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("位置調整", &pack);
    return true;
}

bool FlyingEnemyDistanceKeepMove::isWithinAngleRange() {
    sead::Vector3f target, keep_pos, dir;
    calcTargetPosWithHeightOffset(&target);
    getKeepDir(&dir);
    calcPosInTargetSpace(&keep_pos, dir);

    auto horizontal = keep_pos;
    horizontal -= target;
    horizontal.y = 0.0f;
    horizontal.normalize();
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    return act::isHorizontalDirWithinAngle(pos, target, horizontal, *mAngleRange_s);
}

// NON_MATCHING: The compiler assigns different registers to the normalized directions and
// evaluates the independent squares of the height change and arc length in the opposite order.
bool FlyingEnemyDistanceKeepMove::calcKeepPos(sead::Vector3f* out) {
    if (!out)
        return false;

    const f32 spacing = *mSpaceDistance_s;
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f target, dir, keep_pos;
    calcTargetPosWithHeightOffset(&target);
    getKeepDir(&dir);
    calcPosInTargetSpace(&keep_pos, dir);

    auto tangent = (target - pos).cross(sead::Vector3f::ey);
    tangent.normalize();
    const auto to_keep = keep_pos - pos;
    if (tangent.dot(to_keep) < 0.0f)
        tangent = -tangent;

    // Split the movement step between travel around the target and the height change.
    auto desired_dir = keep_pos - target;
    desired_dir.normalize();
    auto current_dir = pos - target;
    current_dir.normalize();
    const f32 cosine = sead::Mathf::clamp(desired_dir.dot(current_dir), -1.0f, 1.0f);
    const f32 arc = *mBaseDist_s * sead::Mathf::acos(cosine);
    const f32 length = sead::Mathf::sqrt(to_keep.y * to_keep.y + arc * arc);
    auto step = tangent * (arc / length);
    step.y = to_keep.y / length;
    auto result = pos + step * spacing;
    sead::Vector3f offset = sead::Vector3f::zero;
    if (calcAwarenessAvoidOffset(&offset, spacing))
        result += offset;
    *out = result;
    return true;
}

bool FlyingEnemyDistanceKeepMove::calcAwarenessAvoidOffset(sead::Vector3f* out, f32 distance) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f offset;
    offset.set(sead::Vector3f::zero);
    IsEnemyOrAwarenessSearchTargetFilter filter;
    s32 count = 0;
    for (; count < 10; ++count) {
        auto* source = awareness->getSourcePool().getNextSource(&filter);
        if (!source || source->getDistance() > distance)
            break;
        auto dir = source->getLastPos();
        dir -= pos;
        dir.normalize();
        offset -= dir;
    }
    if (count > 0)
        offset *= distance / count;
    *out = offset;
    return true;
}

// NON_MATCHING: Register allocation differs for the offset and the matrix-vector products.
void FlyingEnemyDistanceKeepMove::calcPosInTargetSpace(sead::Vector3f* pos,
                                                       const sead::Vector3f& dir) {
    if (!pos)
        return;

    const auto* target = getEnemyTargetMtx(mActor);
    auto offset = dir * *mBaseDist_s;
    offset.y += *mBaseHeight_s;
    pos->setMul(*target, offset);
}

void FlyingEnemyDistanceKeepMove::calcTargetPosWithHeightOffset(sead::Vector3f* pos) {
    pos->e = getEnemyTargetPos(mActor)->e;
    pos->y += *mBaseHeight_s;
}

}  // namespace uking::ai
