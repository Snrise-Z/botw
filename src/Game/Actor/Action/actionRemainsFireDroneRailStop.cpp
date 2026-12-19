#include "Game/Actor/Action/actionRemainsFireDroneRailStop.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

// Tuning values used to bring the drone on a rail to a stop.
struct KSYS_VISIBILITY_HIDDEN RemainsFireDroneRailStopParams {
    // 0x00
    f32 facingY;
    // 0x04
    f32 facingBlendRate;
    // 0x08
    f32 linearBlendRateX;
    // 0x0c
    f32 linearBlendRateY;
    // 0x10
    f32 linearBlendRateZ;
    // 0x14
    f32 angularBlendRateX;
    // 0x18
    f32 angularBlendRateY;
    // 0x1c
    f32 angularBlendRateZ;
    // 0x20
    f32 maxLinearX;
    // 0x24
    f32 maxLinearY;
    // 0x28
    f32 maxLinearZ;
    // 0x2c
    f32 minLinearX;
    // 0x30
    f32 minLinearY;
    // 0x34
    f32 minLinearZ;
};

KSYS_VISIBILITY_HIDDEN RemainsFireDroneRailStopParams sStopParams = {
    3.0f,   0.1f,           // facingY, facingBlendRate
    0.95f,  0.95f, 0.95f,   // linearBlendRate
    0.65f,  0.9f,  0.65f,   // angularBlendRate
    10.0f,  10.0f, 10.0f,   // maxLinear
    -10.0f, -1.0f, -10.0f,  // minLinear
};

RemainsFireDroneRailStop::RemainsFireDroneRailStop(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainsFireDroneRailStop::~RemainsFireDroneRailStop() = default;

bool RemainsFireDroneRailStop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemainsFireDroneRailStop::enter_(ksys::act::ai::InlineParamPack* params) {
    mUpVec.x = mActor->getMtx().m[0][1];
    mUpVec.y = mActor->getMtx().m[1][1];
    mUpVec.z = mActor->getMtx().m[2][1];
    mTimer = 0;
    mFlags.set(Flag::Changeable);
}

void RemainsFireDroneRailStop::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsFireDroneRailStop::loadParams_() {
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

// NON_MATCHING: the logic and floating point operations are identical; only register allocation
// and instruction scheduling differ, which makes the function slightly smaller.
void RemainsFireDroneRailStop::calc_() {
    ksys::phys::RigidBody* body = mActor->getMainBody();
    if (!body) {
        setFailed();
        return;
    }

    if (sead::Mathf::chase(&mTimer, *mDynStopTime_d, ksys::VFR::instance()->getDeltaFrame()))
        setFinished();

    const sead::Vector3f up(0.0f, 1.0f, 0.0f);
    sead::Vector3f right = up.cross(sead::Vector3f::ez);
    right.normalize();

    sead::Matrix34f targetMtx = sead::Matrix34f::ident;
    targetMtx.setTranslation(*mDynStopPos_d);

    sead::Vector3f curLinearVel;
    body->getLinearVelocity(&curLinearVel);
    sead::Vector3f curAngularVel;
    body->getAngularVelocity(&curAngularVel);
    sead::Vector3f desiredLinearVel;
    sead::Vector3f desiredAngularVel;
    body->computeVelocities(&desiredLinearVel, &desiredAngularVel, targetMtx);

    s32* life = mActor->getLife();
    if (life && *life <= 0) {
        desiredLinearVel.x = 0;
        desiredLinearVel.z = 0;
    }

    const f32 desiredRight = right.dot(desiredLinearVel);
    const f32 currentRight = right.dot(curLinearVel);
    const f32 rightSpeed = sead::Mathf::clamp(desiredRight + (currentRight - desiredRight) *
                                                                 sStopParams.linearBlendRateX,
                                              sStopParams.minLinearX, sStopParams.maxLinearX);

    const f32 desiredUp = up.dot(desiredLinearVel);
    const f32 currentUp = up.dot(curLinearVel);
    const f32 upSpeed =
        sead::Mathf::clamp(desiredUp + (currentUp - desiredUp) * sStopParams.linearBlendRateY,
                           sStopParams.minLinearY, sStopParams.maxLinearY);

    const sead::Vector3f forward = right.cross(up);
    const f32 desiredForward = forward.dot(desiredLinearVel);
    const f32 currentForward = forward.dot(curLinearVel);
    const f32 forwardSpeed = sead::Mathf::clamp(desiredForward + (currentForward - desiredForward) *
                                                                     sStopParams.linearBlendRateZ,
                                                sStopParams.minLinearZ, sStopParams.maxLinearZ);

    const sead::Vector3f linearVel = right * rightSpeed + up * upSpeed + forward * forwardSpeed;
    body->setLinearVelocity(linearVel);

    sead::Vector3f moveDir(linearVel.x - curLinearVel.x, sStopParams.facingY,
                           linearVel.z - curLinearVel.z);
    moveDir.normalize();
    mUpVec.x = mUpVec.x + (moveDir.x - mUpVec.x) * sStopParams.facingBlendRate;
    mUpVec.y = mUpVec.y + (moveDir.y - mUpVec.y) * sStopParams.facingBlendRate;
    mUpVec.z = mUpVec.z + (moveDir.z - mUpVec.z) * sStopParams.facingBlendRate;
    mUpVec.normalize();

    sead::Vector3f axis = mUpVec.cross(sead::Vector3f::ez);
    axis.normalize();
    const sead::Vector3f axisCross = axis.cross(mUpVec);

    targetMtx.setBase(0, axis);
    targetMtx.setBase(1, mUpVec);
    targetMtx.setBase(2, axisCross);

    body->computeVelocities(&desiredLinearVel, &desiredAngularVel, targetMtx);

    const f32 axisAngular =
        axis.dot(desiredAngularVel) +
        (axis.dot(curAngularVel) - axis.dot(desiredAngularVel)) * sStopParams.angularBlendRateX;
    const f32 upAngular =
        mUpVec.dot(desiredAngularVel) +
        (mUpVec.dot(curAngularVel) - mUpVec.dot(desiredAngularVel)) * sStopParams.angularBlendRateY;
    const f32 crossAngular = axisCross.dot(desiredAngularVel) +
                             (axisCross.dot(curAngularVel) - axisCross.dot(desiredAngularVel)) *
                                 sStopParams.angularBlendRateZ;

    body->setAngularVelocity(axis * axisAngular + mUpVec * upAngular + axisCross * crossAngular);
}

}  // namespace uking::action
