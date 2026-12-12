#include "Game/Actor/Camera/Action/actionCameraEventAnim.h"

#include <prim/seadSafeString.h>

#include "KingSystem/Event/evtManager.h"

namespace uking::action {

CameraEventAnim::CameraEventAnim(const InitArg& arg) : CameraEventAnimBase(arg) {}

// NON_MATCHING: clang calls the base destructor instead of inlining it, and emits non-virtual
// thunks for the secondary vtable instead of full destructor copies.
CameraEventAnim::~CameraEventAnim() = default;

void CameraEventAnim::loadEventParamsImpl_() {
    CameraEventAnimBase::loadEventParamsImpl_();

    getDynamicParam_2(&mClipIndex_d, "ClipIndex");
    getDynamicParam_2(&mTargetActor_d, "TargetActor");
    getDynamicParam_2(&mTargetActorPosReferenceMode_d, "TargetActorPosReferenceMode");
    getDynamicParam_2(&mTargetActorDirReferenceMode_d, "TargetActorDirReferenceMode");
    getDynamicParam_2(&mAccept1FrameDelay_d, "Accept1FrameDelay");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

f32 CameraEventAnim::getElapsedTime() const {
    return ksys::evt::Manager::instance()->getClipElapsedTime(*mClipIndex_d);
}

u8 CameraEventAnim::getTargetActor() const {
    return mTargetActorType;
}

void CameraEventAnim::initTargetActor() {
    s32 type = *mTargetActor_d;
    mTargetActorType = static_cast<u32>(type + 1) < 5 ? type : -1;
}

const sead::SafeString& CameraEventAnim::getActorName() const {
    return mActorName_d;
}

const sead::SafeString& CameraEventAnim::getUniqueName() const {
    return mUniqueName_d;
}

u8 CameraEventAnim::getTargetActorPosReferenceMode() const {
    return mTargetActorPosReferenceMode;
}

u8 CameraEventAnim::getTargetActorDirReferenceMode() const {
    return mTargetActorDirReferenceMode;
}

// NON_MATCHING: the unsigned "mode <= 3" test is emitted as a < 4 comparison, which is
// equivalent but decodes differently.
void CameraEventAnim::initTargetActorPosReferenceMode() {
    s32 mode = *mTargetActorPosReferenceMode_d;
    if (static_cast<u32>(mode) <= 3) {
    } else {
        sead::FixedSafeString<128> scene_name;
        sead::FixedSafeString<128> camera_name;
        ksys::evt::getActiveEventFlowPath(mActor, &scene_name, &camera_name);
        mode = 1;
    }
    mTargetActorPosReferenceMode = mode;
}

// NON_MATCHING: the unsigned "mode <= 3" test is emitted as a < 4 comparison, which is
// equivalent but decodes differently.
void CameraEventAnim::initTargetActorDirReferenceMode() {
    s32 mode = *mTargetActorDirReferenceMode_d;
    if (static_cast<u32>(mode) <= 3) {
    } else {
        sead::FixedSafeString<128> scene_name;
        sead::FixedSafeString<128> camera_name;
        ksys::evt::getActiveEventFlowPath(mActor, &scene_name, &camera_name);
        mode = 3;
    }
    mTargetActorDirReferenceMode = mode;
}

bool CameraEventAnim::isAccept1FrameDelay() const {
    return *mAccept1FrameDelay_d;
}

}  // namespace uking::action
