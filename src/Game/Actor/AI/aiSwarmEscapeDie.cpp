#include "Game/Actor/AI/aiSwarmEscapeDie.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

static void getHorizontalCameraDirection(sead::Vector3f* dir) {
    cam::getCameraLookVectorMaybe(dir);
    dir->y = 0.0f;
    dir->normalize();
}

static f32 getCameraDistanceSquaredXZ(const sead::Vector3f& pos) {
    sead::Vector3f camera_pos;
    cam::getCameraPositionMaybe(&camera_pos);
    return sead::Vector2f(camera_pos.x - pos.x, camera_pos.z - pos.z).squaredLength();
}

SwarmEscapeDie::SwarmEscapeDie(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwarmEscapeDie::~SwarmEscapeDie() = default;

bool SwarmEscapeDie::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwarmEscapeDie::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    if (cam::isInCameraFrustum(pos))
        changeToAscend();
    else
        changeToGatherChild();
}

void SwarmEscapeDie::changeToAscend() {
    sead::Vector3f dir;
    getHorizontalCameraDirection(&dir);
    sead::Vector3f camera_pos;
    cam::getCameraPositionMaybe(&camera_pos);

    auto target = dir;
    target *= *mRiseDist_s;
    target += camera_pos;
    target.y += *mRiseHeight_s;
    mTargetPos = target;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("上昇", &pack);
}

void SwarmEscapeDie::changeToGatherChild() {
    sead::Vector3f dir;
    getHorizontalCameraDirection(&dir);
    sead::Vector3f pos;
    if (hasEnemyTarget(mActor)) {
        pos = *getEnemyTargetAttentionPos(mActor);
    } else {
        cam::getCameraPositionMaybe(&pos);
        pos.y += 1.0f;
    }

    auto target = dir;
    target *= *mRiseDist_s * 0.1f;
    target += pos;
    mTargetPos = target;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("集合", &pack);
}

void SwarmEscapeDie::calc_() {
    if (mEscapeTimer.value > *mTime_s ||
        getCameraDistanceSquaredXZ(mActor->getMtx().getTranslation()) >
            sead::Mathf::square(*mEndDist_s)) {
        setFinished();
        return;
    }

    mEscapeTimer.update();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("集合"))
            changeToAscend();
        else if (isCurrentChild("上昇"))
            changeToFleeChild();
        else
            setFinished();
    } else if (isCurrentChild("逃走")) {
        updateFleeTarget();
    }
}

inline void SwarmEscapeDie::updateFleeTarget() {
    sead::Vector3f pos, dir;
    mActor->getMtx().getTranslation(pos);
    mActor->getMtx().getBase(dir, 2);
    dir.normalize();
    mTargetPos = pos + dir * *mEndDist_s;
}

void SwarmEscapeDie::changeToFleeChild() {
    updateFleeTarget();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("逃走", &pack);
}

void SwarmEscapeDie::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwarmEscapeDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseHeight_s, "RiseHeight");
    getStaticParam(&mRiseDist_s, "RiseDist");
    getStaticParam(&mEndDist_s, "EndDist");
}

}  // namespace uking::ai
