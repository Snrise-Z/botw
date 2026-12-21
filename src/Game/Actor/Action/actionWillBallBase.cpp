#include "Game/Actor/Action/actionWillBallBase.h"

#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

// NON_MATCHING: the address of the VFRValue member is materialised in a second callee-saved
// register before the call instead of being formed in the argument register directly; all the
// member initialisations are identical.
WillBallBase::WillBallBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WillBallBase::~WillBallBase() = default;

bool WillBallBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only. The vertical-velocity comparison is lowered differently and the
// member stores are merged into wider stores, but the same values are stored and the same calls
// are made in the same order.
void WillBallBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getMtx().getTranslation(mEntryPos);
    mEnteredVerticalDir = mActor->getVelocity().y > 0.0f ? 1 : -1;

    mSpeedVFRValue.value = 0.01f;
    mSpeedVFRValue.prev_value = 0.01f;

    if (auto* body = mActor->getMainBody()) {
        mSavedGravityFactor = body->getGravityFactor();
        body->setGravityFactor(*mIsGround_s ? 1.0f : 0.0f);

        if (*mIsAddAABBHeight_s) {
            sead::BoundBox3f aabb;
            body->getAabbInLocal(&aabb);
            mTargetPosOffsetY = aabb.getHalfSizeY() + 0.1f;
        } else {
            mTargetPosOffsetY = 0.0f;
        }
    }

    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    const f32 dx = actor_pos.x - target_pos.x;
    const f32 dz = actor_pos.z - target_pos.z;
    const f32 dy = actor_pos.y - (target_pos.y + mTargetPosOffsetY);

    sead::Vector3f dir;
    dir.x = -dx;
    dir.z = -dz;
    dir.y = *mIsGround_s ? 0.0f : -dy;
    dir.normalize();

    if (auto* body = mActor->getMainBody())
        uking::act::setRigidBodyFrameVelocity(body, dir * mSpeedVFRValue.value);

    mIsFinished = true;
}

void WillBallBase::leave_() {
    if (auto* body = mActor->getMainBody())
        body->setGravityFactor(mSavedGravityFactor);
}

// NON_MATCHING: codegen only. The address of the MaxSpeed member is computed into a callee-saved
// register before the first parameter lookup and reused for its call, whereas the compiler forms
// it directly in the argument register; the parameter lookups, keys and order are identical.
void WillBallBase::loadParams_() {
    getStaticParam(&mRotBaseRatio_s, "RotBaseRatio");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mReachRange_s, "ReachRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mIsIgnoreLastSpRot_s, "IsIgnoreLastSpRot");
    getStaticParam(&mIsAddAABBHeight_s, "IsAddAABBHeight");
    getStaticParam(&mIsGround_s, "IsGround");
    getStaticParam(&mAccel_s, "Accel");
}

// NON_MATCHING: codegen only. Register allocation and instruction scheduling differ; the same
// values are computed, selected and stored, including the normalised direction and the two
// distances.
void WillBallBase::calcMoveDir(sead::Vector3f& dir, f32& dist, f32& ratio) {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    const f32 dx = actor_pos.x - target_pos.x;
    const f32 dz = actor_pos.z - target_pos.z;
    const f32 dy = actor_pos.y - (target_pos.y + mTargetPosOffsetY);
    const f32 horizontal_dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    const f32 entry_dx = target_pos.x - mEntryPos.x;
    const f32 entry_dz = target_pos.z - mEntryPos.z;

    sead::Vector3f move_dir;
    move_dir.x = -dx;
    move_dir.z = -dz;
    move_dir.y = *mIsGround_s ? 0.0f : -dy;
    move_dir.normalize();

    dir = move_dir;
    dist = horizontal_dist;
    ratio = horizontal_dist / sead::Mathf::sqrt(entry_dx * entry_dx + entry_dz * entry_dz);
}

// NON_MATCHING: codegen only. Register allocation and instruction scheduling differ throughout:
// the intermediate direction vectors are kept in different registers and reloaded at different
// points, but the same calls, conditions and stored values are produced in the same order.
void WillBallBase::calc_() {
    if (mIsFinished) {
        mIsFinished = false;
        return;
    }

    sead::Vector3f dir;
    f32 dist;
    f32 ratio;
    calcMoveDir(dir, dist, ratio);

    sead::Vector3f move_dir = mActor->getVelocity();
    if (*mIsGround_s)
        move_dir.y = 0.0f;
    move_dir.normalize();

    if (move_dir.x == 0.0f && move_dir.y == 0.0f && move_dir.z == 0.0f) {
        move_dir = dir;
    } else {
        f32 rate;
        f32 angular_speed_max;
        f32 max_angle;
        if (!*mIsIgnoreLastSpRot_s && dist <= *mReachRange_s + *mMaxSpeed_s * 4.0f) {
            const f32 t = sead::Mathf::clamp(1.0f - (dist - *mReachRange_s) / (*mMaxSpeed_s * 4.0f),
                                             0.0f, 1.0f);
            rate = *mRotBaseRatio_s + t * (1.0f - *mRotBaseRatio_s);
            angular_speed_max = sead::Mathf::deg2rad(t * 168.0f + 12.0f);
            max_angle = sead::Mathf::deg2rad(1.0f);
        } else {
            rate = *mRotBaseRatio_s;
            angular_speed_max = *mRotSpeed_s;
            max_angle = *mRotSpeed_s * 0.25f;
        }
        uking::act::chaseVec(&move_dir, dir, rate, angular_speed_max, max_angle);
    }
    move_dir.normalize();

    mSpeedVFRValue += *mAccel_s;
    f32 speed_cap = *mMaxSpeed_s;
    if (!*mIsIgnoreLastSpRot_s)
        speed_cap = sead::Mathf::min(*mMaxSpeed_s, dist);
    mSpeedVFRValue.setToMin(speed_cap);

    if (auto* body = mActor->getMainBody())
        uking::act::setRigidBodyFrameVelocity(body, move_dir * mSpeedVFRValue.value);

    dir.y = 0.0f;
    dir.normalize();
    move_dir.y = 0.0f;
    move_dir.normalize();

    if (dist >= *mReachRange_s && move_dir.dot(dir) >= sead::Mathf::cos(*mTiredAngle_s)) {
        if (!uking::act::hasSteepContact(mActor, false))
            return;
        auto* contact = uking::act::getSteepContact(mActor, 0);
        if (!contact)
            return;
        if (ksys::act::isWeaponProfile(&contact->link))
            return;
        if (-contact->separatingNormal.dot(move_dir) < 0.70710677f)
            return;
        setFailed();
        return;
    }

    setFinished();
}

}  // namespace uking::action
