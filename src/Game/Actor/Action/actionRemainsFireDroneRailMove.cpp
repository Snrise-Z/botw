#include "Game/Actor/Action/actionRemainsFireDroneRailMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

// Tuning values used to steer the drone along its rail.
struct KSYS_VISIBILITY_HIDDEN RemainsFireDroneRailMoveParams {
    // 0x00
    f32 facingY;
    // 0x04
    f32 facingBlendRate;
    // 0x08
    f32 linearBlendRateNormalX;
    // 0x0c
    f32 linearBlendRateNormalY;
    // 0x10
    f32 linearBlendRateNormalZ;
    // 0x14
    f32 angularBlendRateX;
    // 0x18
    f32 angularBlendRateY;
    // 0x1c
    f32 angularBlendRateZ;
    // 0x20
    f32 maxLinearNormalX;
    // 0x24
    f32 maxLinearNormalY;
    // 0x28
    f32 maxLinearNormalZ;
    // 0x2c
    f32 minLinearNormalX;
    // 0x30
    f32 minLinearNormalY;
    // 0x34
    f32 minLinearNormalZ;
    // 0x38
    f32 linearBlendRateSlowX;
    // 0x3c
    f32 linearBlendRateSlowY;
    // 0x40
    f32 linearBlendRateSlowZ;
    // 0x44
    f32 maxLinearSlowX;
    // 0x48
    f32 maxLinearSlowY;
    // 0x4c
    f32 maxLinearSlowZ;
    // 0x50
    f32 minLinearSlowX;
    // 0x54
    f32 minLinearSlowY;
    // 0x58
    f32 minLinearSlowZ;
};

KSYS_VISIBILITY_HIDDEN RemainsFireDroneRailMoveParams sParams = {
    3.0f,   0.1f,           // facingY, facingBlendRate
    0.995f, 0.95f, 0.995f,  // linearBlendRateNormal
    0.95f,  0.95f, 0.95f,   // angularBlendRate
    1.0f,   3.0f,  7.0f,    // maxLinearNormal
    -1.0f,  -1.0f, -1.0f,   // minLinearNormal
    0.8f,   0.95f, 0.8f,    // linearBlendRateSlow
    5.0f,   5.0f,  5.0f,    // maxLinearSlow
    -5.0f,  -1.0f, -5.0f,   // minLinearSlow
};

RemainsFireDroneRailMove::RemainsFireDroneRailMove(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainsFireDroneRailMove::~RemainsFireDroneRailMove() = default;

bool RemainsFireDroneRailMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemainsFireDroneRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mUpVec.x = mActor->getMtx().m[0][1];
    mUpVec.y = mActor->getMtx().m[1][1];
    mUpVec.z = mActor->getMtx().m[2][1];
    mFlags.set(Flag::Changeable);
}

void RemainsFireDroneRailMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsFireDroneRailMove::loadParams_() {
    getStaticParam(&mNearDistance_s, "NearDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

// NON_MATCHING: identical logic; codegen differs only in register allocation, stack slot
// assignment and instruction scheduling.
void RemainsFireDroneRailMove::calc_() {
    ksys::phys::RigidBody* body = mActor->getMainBody();
    if (!body) {
        setFailed();
        return;
    }

    const sead::Vector3f pos(mActor->getMtx().m[0][3], mActor->getMtx().m[1][3],
                             mActor->getMtx().m[2][3]);
    const sead::Vector3f& target = *mTargetPos_d;
    if ((target - pos).length() < *mNearDistance_s)
        setFinished();

    sead::Vector3f dir = target - pos;
    dir.normalize();

    const sead::Vector3f up(0.0f, 1.0f, 0.0f);
    sead::Vector3f right = up.cross(dir);
    right.normalize();

    sead::Matrix34f targetMtx = sead::Matrix34f::ident;
    targetMtx.setTranslation(target);

    sead::Vector3f curLinearVel;
    body->getLinearVelocity(&curLinearVel);
    sead::Vector3f curAngularVel;
    body->getAngularVelocity(&curAngularVel);
    sead::Vector3f desiredLinearVel;
    sead::Vector3f desiredAngularVel;
    body->computeVelocities(&desiredLinearVel, &desiredAngularVel, targetMtx);

    const f32 speed = *mTargetSpeed_a;

    f32 maxLinearX = sParams.maxLinearNormalX;
    f32 maxLinearY = sParams.maxLinearNormalY;
    f32 maxLinearZ = sParams.maxLinearNormalZ;
    f32 minLinearX = sParams.minLinearNormalX;
    f32 minLinearY = sParams.minLinearNormalY;
    f32 minLinearZ = sParams.minLinearNormalZ;
    f32 linearBlendRateX = sParams.linearBlendRateNormalX;
    f32 linearBlendRateY = sParams.linearBlendRateNormalY;
    f32 linearBlendRateZ = sParams.linearBlendRateNormalZ;

    if (speed < 0.2f && speed < mPrevTargetSpeed) {
        desiredLinearVel.x *= 0.5f;
        desiredLinearVel.z *= 0.5f;
        maxLinearX = sParams.maxLinearSlowX;
        maxLinearY = sParams.maxLinearSlowY;
        maxLinearZ = sParams.maxLinearSlowZ;
        minLinearX = sParams.minLinearSlowX;
        minLinearY = sParams.minLinearSlowY;
        minLinearZ = sParams.minLinearSlowZ;
        linearBlendRateX = sParams.linearBlendRateSlowX;
        linearBlendRateY = sParams.linearBlendRateSlowY;
        linearBlendRateZ = sParams.linearBlendRateSlowZ;
    }

    s32* life = mActor->getLife();
    if (life && *life <= 0) {
        desiredLinearVel.x = 0;
        desiredLinearVel.z = 0;
    }

    mPrevTargetSpeed = speed;

    const f32 desiredRight = right.dot(desiredLinearVel);
    const f32 currentRight = right.dot(curLinearVel);
    const f32 rightSpeed = sead::Mathf::clamp(
        desiredRight + (currentRight - desiredRight) * linearBlendRateX, minLinearX, maxLinearX);

    const f32 desiredUp = up.dot(desiredLinearVel);
    const f32 currentUp = up.dot(curLinearVel);
    const f32 upSpeed = sead::Mathf::clamp(desiredUp + (currentUp - desiredUp) * linearBlendRateY,
                                           minLinearY, maxLinearY);

    const sead::Vector3f forward = right.cross(up);
    const f32 desiredForward = forward.dot(desiredLinearVel);
    const f32 currentForward = forward.dot(curLinearVel);
    const f32 forwardSpeed =
        sead::Mathf::clamp(desiredForward + (currentForward - desiredForward) * linearBlendRateZ,
                           minLinearZ, maxLinearZ);

    const sead::Vector3f linearVel = right * rightSpeed + up * upSpeed + forward * forwardSpeed;
    body->setLinearVelocity(linearVel);

    sead::Vector3f moveDir(linearVel.x - curLinearVel.x, sParams.facingY,
                           linearVel.z - curLinearVel.z);
    moveDir.normalize();
    mUpVec.x = mUpVec.x + (moveDir.x - mUpVec.x) * sParams.facingBlendRate;
    mUpVec.y = mUpVec.y + (moveDir.y - mUpVec.y) * sParams.facingBlendRate;
    mUpVec.z = mUpVec.z + (moveDir.z - mUpVec.z) * sParams.facingBlendRate;
    mUpVec.normalize();

    sead::Vector3f axis = right.cross(sead::Vector3f::ez);
    axis.normalize();
    sead::Vector3f axisCross = axis.cross(right);

    targetMtx.setBase(0, axis);
    targetMtx.setBase(1, right);
    targetMtx.setBase(2, axisCross);

    body->computeVelocities(&desiredLinearVel, &desiredAngularVel, targetMtx);

    const f32 axisAngular =
        axis.dot(desiredAngularVel) +
        (axis.dot(desiredLinearVel) - axis.dot(desiredAngularVel)) * sParams.angularBlendRateX;
    const f32 rightAngular =
        right.dot(desiredAngularVel) +
        (right.dot(desiredLinearVel) - right.dot(desiredAngularVel)) * sParams.angularBlendRateY;
    const f32 crossAngular = axisCross.dot(desiredAngularVel) +
                             (axisCross.dot(desiredLinearVel) - axisCross.dot(desiredAngularVel)) *
                                 sParams.angularBlendRateZ;
    body->setAngularVelocity(axis * axisAngular + right * rightAngular + axisCross * crossAngular);
}

}  // namespace uking::action
