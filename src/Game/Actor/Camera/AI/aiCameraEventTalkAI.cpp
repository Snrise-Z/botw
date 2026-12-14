#include "Game/Actor/Camera/AI/aiCameraEventTalkAI.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventTalkAI::CameraEventTalkAI(const InitArg& arg) : CameraEventTalk(arg) {}

void CameraEventTalkAI::loadEventParamsImpl_() {
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam_2(&mCameraReset_d, "CameraReset");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

f32 CameraEventTalkAI::getHeightOffset() const {
    return *mHeightOffset_s;
}

bool CameraEventTalkAI::isAutoMode() const {
    return *mCameraReset_d;
}

bool CameraEventTalkAI::isNoConnect() const {
    return *mNoConnect_d;
}

// NON_MATCHING: codegen only. The compiler schedules the pose maths differently and keeps fewer
// values alive across it, so the pose components are assigned to different registers and the
// function uses a smaller stack frame.
void CameraEventTalkAI::initCameraPose() {
    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::acquirePlayerActor_0(&accessor);
    if (!accessor.hasProc())
        return;

    const sead::Matrix34f& actor_mtx = accessor.getActorMtx();

    auto& pose = camera->getControlBlock().getPose();

    // Start from a fixed basis and rotate it into the actor's frame.
    pose.mMatrix.m[0][0] = -1.0f;
    pose.mMatrix.m[0][1] = -0.0f;
    pose.mMatrix.m[0][2] = -8.742277657347586e-08f;
    pose.mMatrix.m[0][3] = 0.0f;
    pose.mMatrix.m[1][0] = -0.0f;
    pose.mMatrix.m[1][1] = 1.0f;
    pose.mMatrix.m[1][2] = -0.0f;
    pose.mMatrix.m[1][3] = 0.0f;
    pose.mMatrix.m[2][0] = 8.742277657347586e-08f;
    pose.mMatrix.m[2][1] = -0.0f;
    pose.mMatrix.m[2][2] = -1.0f;
    pose.mMatrix.m[2][3] = 0.0f;
    pose.mMatrix = actor_mtx * pose.mMatrix;

    // Place the camera five units in front of the actor, facing it.
    sead::Vector3f dir = actor_mtx.getBase(2);
    const f32 length = dir.length();
    if (length > 0.0f)
        dir *= 5.0f / length;

    const sead::Vector3f pos = actor_mtx.getTranslation() + dir;
    pose.mMatrix.setTranslation(pos);
    pose.mTargetPos = sead::Vector3f(pos.x, pos.y + 2.5f, pos.z);
    pose.mTargetPosLow = sead::Vector3f(pos.x, pos.y + 1.5f, pos.z);
}

}  // namespace uking::ai
