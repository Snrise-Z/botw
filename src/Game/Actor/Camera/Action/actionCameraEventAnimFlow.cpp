#define CAMERA_EVENT_ANIM_FLOW_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/Camera/Action/actionCameraEventAnimFlow.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

CameraEventAnimFlow::CameraEventAnimFlow(const InitArg& arg) : CameraEventAnimFlowBase(arg) {}

CameraEventAnimFlow::~CameraEventAnimFlow() = default;

void CameraEventAnimFlow::loadEventParamsImpl_() {
    CameraEventAnimBase::loadEventParamsImpl_();

    getDynamicParam_2(&mTargetActor_d, "TargetActor");
    getDynamicParam_2(&mTargetActorPosReferenceMode_d, "TargetActorPosReferenceMode");
    getDynamicParam_2(&mTargetActorDirReferenceMode_d, "TargetActorDirReferenceMode");
    getDynamicParam_2(&mAccept1FrameDelay_d, "Accept1FrameDelay");
    getDynamicParam(&mActorName, "ActorName");
    getDynamicParam(&mUniqueName, "UniqueName");
}

u8 CameraEventAnimFlow::getTargetActor() const {
    return mTargetActor;
}

void CameraEventAnimFlow::initTargetActor() {
    const s32 target = *mTargetActor_d;
    mTargetActor = static_cast<u8>(static_cast<u32>(target + 1) < 5 ? target : -1);
}

const sead::SafeString& CameraEventAnimFlow::getActorName() const {
    return mActorName;
}

const sead::SafeString& CameraEventAnimFlow::getUniqueName() const {
    return mUniqueName;
}

u8 CameraEventAnimFlow::getTargetActorPosReferenceMode() const {
    return mTargetActorPosReferenceMode;
}

void CameraEventAnimFlow::initTargetActorPosReferenceMode() {
    const u32 mode = *mTargetActorPosReferenceMode_d;
    if (mode <= 3) {
        mTargetActorPosReferenceMode = static_cast<u8>(mode);
        return;
    }

    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> flow_path;
    ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
    mTargetActorPosReferenceMode = 1;
}

u8 CameraEventAnimFlow::getTargetActorDirReferenceMode() const {
    return mTargetActorDirReferenceMode;
}

void CameraEventAnimFlow::initTargetActorDirReferenceMode() {
    const u32 mode = *mTargetActorDirReferenceMode_d;
    if (mode <= 3) {
        mTargetActorDirReferenceMode = static_cast<u8>(mode);
        return;
    }

    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> flow_path;
    ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
    mTargetActorDirReferenceMode = 3;
}

bool CameraEventAnimFlow::isAccept1FrameDelay() const {
    return *mAccept1FrameDelay_d;
}

}  // namespace uking::action
