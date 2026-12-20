#include "Game/Actor/AI/aiGanonStateChangeRoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// Distance (in world units) from the target at which the actor is considered to have reached the
/// wall. The child that clings to the wall only takes over once the actor is farther away from its
/// home position than this distance minus a small margin.
f32 cWallDistance = 47.0f;

GanonStateChangeRoot::GanonStateChangeRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonStateChangeRoot::~GanonStateChangeRoot() = default;

bool GanonStateChangeRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonStateChangeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* cc = getActor()->getCharacterController()) {
        sead::Vector3f up = sead::Vector3f::ey;
        cc->setGravity(up * -29.0f);
        cc->setUpDirection(up);
    }

    changeToHeadToWallChild();
    mChangeTimer = 600.0f;
}

void GanonStateChangeRoot::leave_() {
    resumeActorBoneControl(getActor());
}

void GanonStateChangeRoot::changeToHeadToWallChild() {
    // The original fetches the home position here but never reads it back; only the call itself is
    // observable.
    {
        sead::Vector3f home;
        getActor()->getHomePos(&home);
    }

    const sead::Vector3f pos = getActor()->getMtx().getTranslation();
    const sead::Vector3f target = *mTargetPos_d;
    sead::Vector3f dir = pos - target;
    dir.y = 0.0f;
    dir.normalize();
    const sead::Vector3f dst = pos + dir * (cWallDistance * cWallDistance);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(dst, "DstPos", -1);
    params.addBool(false, "IsChangeable", -1);
    changeChild("壁に向かう", &params);
}

void GanonStateChangeRoot::changeToClingToWallChild() {
    ksys::act::ai::InlineParamPack params;

    sead::Vector3f pos;
    uking::act::calcPosOffsetPerpToHomeDir(&pos, getActor());
    params.addVec3(pos, "TargetPos", -1);
    changeChild("壁張り付き", &params);
}

void GanonStateChangeRoot::calc_() {
    clearBoneControlLookAt(getActor());

    if (isCurrentChild("壁に向かう")) {
        sead::Vector3f home;
        getActor()->getHomePos(&home);

        const sead::Vector3f pos = getActor()->getMtx().getTranslation();
        const f32 dx = pos.x - home.x;
        const f32 dz = pos.z - home.z;
        if (dx * dx + dz * dz >= (cWallDistance - 10.0f) * (cWallDistance - 10.0f))
            changeToClingToWallChild();

        ksys::Timer::update(&mChangeTimer, -1.0f);
        if (mChangeTimer < 0.0f)
            setFailed();
    } else {
        sead::Vector3f pos;
        uking::act::calcPosOffsetPerpToHomeDir(&pos, getActor());
        getCurrentChild()->setDynamicParam(pos, "TargetPos");
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
    }
}

void GanonStateChangeRoot::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
