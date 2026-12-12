#include "Game/Actor/AI/aiSwitchWheel.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2HandleSLink.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace uking::ai {

namespace {

bool isHandleValid(xlink2::HandleSLink* handle) {
    xlink2::Event* event = handle->getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle->getCreateId());
}

/// Fades or kills the event held by `handle`, mirroring xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 time) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));

    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));

    handle->getEvent()->fade(time);
}

}  // namespace

SwitchWheel::SwitchWheel(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchWheel::~SwitchWheel() {
    if (mHandle != nullptr) {
        delete mHandle;
        mHandle = nullptr;
    }
}

bool SwitchWheel::init_(sead::Heap* heap) {
    mHandle = new (heap) xlink2::HandleSLink;
    return true;
}

// NON_MATCHING: the original copies the home rotation matrix with a vectorised load/store
// sequence while this build emits scalar loads and stores; the copied values are identical.
void SwitchWheel::enter_(ksys::act::ai::InlineParamPack* params) {
    mRotationInvMtx = mActor->getHomeMtx();
    mRotationInvMtx.setInverse(mRotationInvMtx);
    changeChild("待機");
}

void SwitchWheel::leave_() {
    if (mHandle != nullptr)
        fadeHandle(mHandle, -1);
}

void SwitchWheel::loadParams_() {
    getStaticParam(&mRotateStartRad_s, "RotateStartRad");
    getStaticParam(&mRotateEndRad_s, "RotateEndRad");
    getStaticParam(&mReverseEndRad_s, "ReverseEndRad");
    getStaticParam(&mReverseStartRad_s, "ReverseStartRad");
    getStaticParam(&mIsAbleToReverse_s, "IsAbleToReverse");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
}

bool SwitchWheel::handleMessage_(const ksys::Message& message) {
    // 0x3000003: forces the wheel back into the idle state.
    if (message.getType().value != 0x3000003)
        return false;
    if (isCurrentChild("待機"))
        return false;

    changeChild("待機");
    return true;
}

// NON_MATCHING: same logic; the original emits different conditional-branch codes for the
// floating-point comparisons and lays out the shared child-change / sound blocks differently, so
// register allocation and instruction scheduling differ.
void SwitchWheel::calc_() {
    sead::Vector3f angular_velocity = sead::Vector3f::zero;
    if (auto* body = mActor->getMainBody())
        body->getAngularVelocity(&angular_velocity);

    // Convert the wheel's angular velocity into the rotation speed of its axis.
    angular_velocity = mRotationInvMtx * angular_velocity;

    f32 rotation;
    switch (*mRotAxis_m) {
    case 0:
        rotation = angular_velocity.x;
        break;
    case 1:
        rotation = angular_velocity.y;
        break;
    case 2:
        rotation = angular_velocity.z;
        break;
    default:
        rotation = 0.0f;
        break;
    }

    // 待機: idle, 回転: rotating, 逆回転: rotating backwards.
    const char* next = nullptr;
    if (*mIsAbleToReverse_s) {
        if (isCurrentChild("待機")) {
            if (rotation >= *mRotateStartRad_s) {
                next = "回転";
            } else if (rotation > *mReverseStartRad_s) {
                // Between the reverse and forward thresholds: stay idle.
            } else {
                next = "逆回転";
            }
        } else if (isCurrentChild("回転")) {
            if (rotation <= *mRotateEndRad_s)
                next = "待機";
        } else if (isCurrentChild("逆回転")) {
            if (rotation >= *mReverseEndRad_s)
                next = "待機";
        }
    } else {
        if (rotation >= *mRotateStartRad_s) {
            if (!isCurrentChild("回転"))
                next = "回転";
        } else if (rotation <= *mRotateEndRad_s) {
            if (!isCurrentChild("待機"))
                next = "待機";
        }
    }

    if (next != nullptr) {
        changeChild(next);
    } else if (mHandle != nullptr) {
        if (sead::Mathf::abs(rotation) > 0.0f) {
            if (!isHandleValid(mHandle))
                ksys::snd::emitSLink(mActor, "Roll", mHandle);
        } else {
            fadeHandle(mHandle, -1);
        }
    }
}

}  // namespace uking::ai
