#include "Game/Actor/AI/aiDgnObj_DLC_Faucet.h"

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::ai {

DgnObj_DLC_Faucet::DgnObj_DLC_Faucet(const InitArg& arg)
    : Ai(arg), mFlowDirAdjustDelegate(this, &DgnObj_DLC_Faucet::adjustFlowDirToActorAxis) {}

DgnObj_DLC_Faucet::~DgnObj_DLC_Faucet() = default;

bool DgnObj_DLC_Faucet::init_(sead::Heap* heap) {
    auto* actor = mActor;
    auto* tgt_body = actor->getTgtBody();
    mHasNoTgtBody = tgt_body == nullptr;
    if (tgt_body == nullptr)
        return true;

    if (!sead::IsDerivedFrom<uking::act::DynamicActor>(actor))
        return false;

    static_cast<uking::act::DynamicActor*>(actor)->mImpulseAdjustDelegate = &mFlowDirAdjustDelegate;
    return true;
}

void DgnObj_DLC_Faucet::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody()) {
        sead::Matrix34f mtx;
        body->getTransform(&mtx);
        body->setGravityFactor(0.0f);
        mUpDir.x = mtx.m[0][1];
        mUpDir.y = mtx.m[1][1];
        mUpDir.z = mtx.m[2][1];
    }

    mMoveSoundPlayed = false;
}

void DgnObj_DLC_Faucet::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DgnObj_DLC_Faucet::loadParams_() {}

void DgnObj_DLC_Faucet::calc_() {
    if (mHasNoTgtBody)
        updateRotationStateByAngularVelocity();
    else
        applyTiltDampingImpulse();
}

// NON_MATCHING: the direction vector is kept live in a different way across the intervening
// calls, which also changes the stack frame; there is no semantic difference.
void DgnObj_DLC_Faucet::adjustFlowDirToActorAxis(uking::act::AttackImpulseParams* params) {
    params->mAdjustDirection = false;

    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget) &&
        params->mSourceInfo != nullptr)
        return;

    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f axis{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    sead::Vector3f actor_pos = mtx.getTranslation();
    const f32 flow_dir_len = params->mImpulse.length();

    if (params->mSourceInfo != nullptr) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&params->mSourceInfo->mAttackerLink, &accessor) &&
            accessor.isPlayerProfile()) {
            sead::Vector3f dir = actor_pos - params->mSourceInfo->mMtx.getTranslation();
            const f32 len = dir.length();
            if (len > 0.0f)
                dir *= 1.0f / len;
            params->mImpulse = dir * flow_dir_len;
        }
    }

    const f32 proj = axis.dot(params->mImpulse);
    params->mImpulse = axis * proj;
}

// NON_MATCHING: the components of the cross product are summed in a different order, which also
// leaves the final zero-speed branch inverted; there is no semantic difference.
void DgnObj_DLC_Faucet::updateRotationStateByAngularVelocity() {
    auto* body = mActor->getMainBody();
    if (body == nullptr)
        return;

    sead::Vector3f ang_vel;
    body->getAngularVelocity(&ang_vel);

    const f32 speed = ang_vel.length();
    if (speed > 0.0f)
        ang_vel *= 1.0f / speed;

    if (speed > 1.0f) {
        if (mRotationState != 1 && !mMoveSoundPlayed) {
            ksys::snd::searchAndEmitSLink(mActor, "StartMoveFast", false);
            mMoveSoundPlayed = true;
        }
        mRotationState = 1;
        body->setAngularVelocity(ang_vel * 3.0f);
        return;
    }

    if (speed <= 0.02f) {
        mRotationState = 0;
        body->setAngularVelocity(ang_vel * 0.0f);
        mTiltCheckTimer = 60;
        mMoveSoundPlayed = false;
        return;
    }

    if (mRotationState == 3) {
        body->setAngularVelocity(ang_vel * 0.0f);
        mMoveSoundPlayed = false;
        return;
    }

    mRotationState = 2;

    sead::Matrix34f mtx;
    body->getTransform(&mtx);
    sead::Vector3f axis{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    const f32 dot = axis.dot(mUpDir);
    const f32 angle = sead::Mathf::atan2(axis.cross(mUpDir).length(), dot);

    if (--mTiltCheckTimer <= 0) {
        const f32 step = sead::Mathf::deg2rad(120.0f);
        const f32 tolerance = sead::Mathf::deg2rad(18.0f);
        const bool near_aligned = sead::Mathf::abs(angle + step) < tolerance ||
                                  sead::Mathf::abs(angle) < tolerance ||
                                  sead::Mathf::abs(angle - step) < tolerance;
        if (near_aligned) {
            mRotationState = 3;
            body->setAngularVelocity(ang_vel * 0.0f);
            mMoveSoundPlayed = false;
            return;
        }
    }

    if (speed != 0.0f)
        return;
    mMoveSoundPlayed = false;
}

// NON_MATCHING: the tilt comparison folds the dot product differently, so the zero check is
// emitted with a different condition code; there is no semantic difference.
void DgnObj_DLC_Faucet::applyTiltDampingImpulse() {
    auto* body = mActor->getMainBody();
    if (body == nullptr)
        return;
    if (!mActor->checkBasicSig())
        return;

    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f axis{mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]};
    const sead::Vector3f up = sead::Vector3f::ey;
    const f32 dot = axis.dot(up);
    sead::Vector3f impulse = -(up * dot);

    if (dot <= 0.0f) {
        mTiltImpulseStrength = 0.0f;
        return;
    }

    mTiltImpulseStrength = sead::Mathf::clampMax(mTiltImpulseStrength + 0.01f, 1.0f);
    if (dot >= 0.999f)
        return;

    impulse *= body->getMass();
    impulse *= 0.3f;
    impulse *= mTiltImpulseStrength;
    body->applyLinearImpulse(impulse);
}

}  // namespace uking::ai
