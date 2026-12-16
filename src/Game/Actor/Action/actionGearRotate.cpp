#include "Game/Actor/Action/actionGearRotate.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2HandleSLink.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace uking::action {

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

GearRotate::GearRotate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GearRotate::~GearRotate() {
    if (mHandle != nullptr) {
        delete mHandle;
        mHandle = nullptr;
    }
}

bool GearRotate::init_(sead::Heap* heap) {
    mHandle = new (heap) xlink2::HandleSLink;
    return true;
}

// NON_MATCHING: the compiler keeps the two angular velocity components in the opposite
// floating-point temporaries and copies the rotation base vector with paired memory accesses
// instead of separate ones; codegen only, the logic and all values are identical.
void GearRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (*mIsTwoWayGear_s) {
        // Start from the gear's current rotation, projected onto its rotation axis.
        if (auto* body = actor->getMainBody()) {
            sead::Vector3f angular_velocity = body->getAngularVelocity();
            const f32 speed = angular_velocity.length();
            angular_velocity.normalize();
            sead::Vector3f axis = actor->getMtx().getBase(2);
            axis.normalize();
            const f32 dot = angular_velocity.dot(axis);
            const f32 signed_speed = dot < 0.0f ? -speed : speed;
            mAngularSpeed.value = signed_speed;
            mAngularSpeed.prev_value = signed_speed;
        }

        mRotateSpeed = *mRotateSpeed_m;
        if (*mDgnRotDir_m == 0)
            mRotateSpeed = -mRotateSpeed;
        if (*mIsReverse_s)
            mRotateSpeed = -mRotateSpeed;
    } else {
        f32 speed = *mRotateSpeed_m;
        speed = *mDgnRotDir_m == 0 ? -speed : speed;
        speed = *mIsReverse_s ? -speed : speed;
        mAngularSpeed.value = speed;
        mAngularSpeed.prev_value = speed;
        mRotateSpeed = speed;
    }

    actor->emitBasicSigOn();
    mPrevBaseVec = actor->getMtx().getBase(0);
    mStopCheckAngle =
        *mRotateSpeed_m * *mStopCheckSpdRate_s * ksys::VFR::instance()->getDeltaFrame() / 30.0f;
}

void GearRotate::leave_() {
    if (mHandle != nullptr)
        fadeHandle(mHandle, -1);
}

void GearRotate::loadParams_() {
    getStaticParam(&mStopCheckSpdRate_s, "StopCheckSpdRate");
    getStaticParam(&mCheckSpdIdlingRate_s, "CheckSpdIdlingRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mIsTwoWayGear_s, "IsTwoWayGear");
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

bool GearRotate::handleMessage_(const ksys::Message& message) {
    // 0x3000003: the gear has stopped, so drop the link signal.
    if (message.getType().value == 0x3000003)
        mActor->emitBasicSigOff();
    return false;
}

// NON_MATCHING: the compiler swaps the temporaries used for `this` and the rotation-speed object
// and lays out the floating-point arithmetic and the signal-check branches differently; codegen
// only, the logic and all values are identical.
void GearRotate::calc_() {
    auto* actor = mActor;
    mAngularSpeed.chase(mRotateSpeed, *mRotateSpeed_m * 0.04f);
    mAngularSpeed.updateStats();

    if (auto* body = actor->getMainBody()) {
        sead::Vector3f axis = actor->getMtx().getBase(2);
        axis.normalize();
        body->setAngularVelocity(axis * mAngularSpeed.value);
    }

    if (*mIsTwoWayGear_s) {
        if (!actor->checkLinkBasicSig())
            actor->emitBasicSigOn();
    } else {
        const f32 dot = actor->getMtx().getBase(0).dot(mPrevBaseVec);
        const f32 threshold = sead::Mathf::cos(mStopCheckAngle);
        mStopCheckAngle =
            *mRotateSpeed_m * *mStopCheckSpdRate_s * ksys::VFR::instance()->getDeltaFrame() / 30.0f;
        // Only signal that the gear is rotating while it actually turns faster than the threshold.
        if (actor->checkLinkBasicSig() || dot >= threshold) {
            if (dot >= threshold && actor->checkLinkBasicSig())
                actor->emitBasicSigOff();
        } else {
            actor->emitBasicSigOn();
        }
    }

    mPrevBaseVec = actor->getMtx().getBase(0);

    if (mHandle != nullptr) {
        if (sead::Mathf::abs(mAngularSpeed.value) > 0.0f) {
            if (!isHandleValid(mHandle))
                ksys::snd::emitSLink(actor, "Roll", mHandle);
        } else {
            fadeHandle(mHandle, -1);
        }
    }
}

}  // namespace uking::action
