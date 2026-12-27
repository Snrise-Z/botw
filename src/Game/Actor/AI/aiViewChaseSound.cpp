#include "Game/Actor/AI/aiViewChaseSound.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

ViewChaseSound::ViewChaseSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ViewChaseSound::~ViewChaseSound() = default;

bool ViewChaseSound::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline bool ViewChaseSound::isTargetInSight() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    ksys::act::AwarenessSightSensorParam param;
    if (auto* sight = awareness->mSightSensor)
        sight->getParam(&param);

    const auto target = *mTargetPos_d;
    sead::Vector3f origin;
    mActor->getMtx().getTranslation(origin);
    const auto forward = mActor->getMtx().getBase(2);
    // This AI passes the alert angle and minimum height as the cone's height limits,
    // and the alert maximum height as its angle, unlike the sight sensor itself.
    return act::isPosInConeAndUnobstructed(target, origin, forward, param.mAlertRadius,
                                           param.mAlertAngle, param.mAlertHeightMin,
                                           param.mAlertHeightMax, 1.0f, 1.2f);
}

void ViewChaseSound::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isTargetInSight()) {
        changeChild("見まわし");
        return;
    }

    auto direction = *mTargetPos_d;
    direction -= mActor->getMtx().getTranslation();
    direction.normalize();
    if (direction.dot(mActor->getMtx().getBase(2)) >= sead::Mathf::cos(*mTurnDir_s))
        updateChaseKind(true);
    else
        changeToRotateChild();
}

static void projectToGround(sead::Vector3f* target) {
    act::raycastBgAlongDirMaybe(10.0f, target, *target, -sead::Vector3f::ey);
}

void ViewChaseSound::changeToRotateChild() {
    ksys::act::ai::InlineParamPack pack;
    auto target = *mTargetPos_d;
    projectToGround(&target);
    pack.addVec3(target, "TargetPos", -1);
    changeChild("回転", &pack);
}

void ViewChaseSound::changeToChase() {
    ksys::act::ai::InlineParamPack pack;
    auto target = *mTargetPos_d;
    projectToGround(&target);
    pack.addVec3(target, "TargetPos", -1);
    changeChild("追跡", &pack);
}

void ViewChaseSound::changeToStraightLineChase() {
    ksys::act::ai::InlineParamPack pack;
    auto target = *mTargetPos_d;
    projectToGround(&target);
    pack.addVec3(target, "TargetPos", -1);
    changeChild("直線追跡", &pack);
}

bool ViewChaseSound::updateChaseKind(bool force) {
    auto* nav = mActor->getNavMeshCharacter();
    const f32 tolerance = nav ? nav->getSearchRadius() * nav->getSearchRadiusScale() : 0.0f;
    if (act::checkNavMeshLineOfSightFromActorToTargetWithRadius(mActor, mTargetPos_d, nullptr,
                                                                tolerance, 10.0f)) {
        if (!force && isCurrentChild("直線追跡"))
            return false;
        changeToStraightLineChase();
    } else {
        if (!force && isCurrentChild("追跡"))
            return false;
        changeToChase();
    }
    return true;
}

void ViewChaseSound::calc_() {
    if (isCurrentChild("見まわし")) {
        clearBoneControlLookAt(mActor);
    } else {
        const auto target = *mTargetPos_d;
        setBoneControlLookAtPosWithOffset(mActor, target);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("追跡") || isCurrentChild("直線追跡")) {
            changeChild("見まわし");
        } else if (isCurrentChild("回転")) {
            if (isTargetInSight())
                changeChild("見まわし");
            else
                updateChaseKind(false);
        } else {
            setFinished();
        }
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("追跡") || isCurrentChild("直線追跡")) {
            if (isTargetInSight()) {
                changeChild("見まわし");
                return;
            }
            if (updateChaseKind(false))
                return;
        } else if (isCurrentChild("回転")) {
            // The rotation child still receives its final target below.
            if (isTargetInSight())
                changeChild("見まわし");
        }
    }
    auto target = *mTargetPos_d;
    projectToGround(&target);
    child->setDynamicParam(target, "TargetPos");
}

void ViewChaseSound::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ViewChaseSound::loadParams_() {
    getStaticParam(&mTurnDir_s, "TurnDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
