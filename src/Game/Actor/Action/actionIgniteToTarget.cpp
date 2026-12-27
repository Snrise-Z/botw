#include "Game/Actor/Action/actionIgniteToTarget.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadBitUtil.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

IgniteToTarget::IgniteToTarget(const InitArg& arg) : OnetimeStopASPlay(arg) {}

IgniteToTarget::~IgniteToTarget() = default;

bool IgniteToTarget::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void IgniteToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void IgniteToTarget::leave_() {
    OnetimeStopASPlay::leave_();
}

void IgniteToTarget::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
    getStaticParam(&mBaseNode_s, "BaseNode");
}

void IgniteToTarget::calc_() {
    OnetimeStopASPlay::calc_();
}

// NON_MATCHING: The bone and model unit indices are checked in reverse order. Clang spills the
// base rotation components differently and uses more individual stores for the launch matrix.
void IgniteToTarget::initSpawnedActorTransformAndVelocity(ksys::act::BaseProcHandle* handle) {
    if (!handle)
        return;

    auto* owner = mActor;
    auto* actor = sead::DynamicCast<ksys::act::Actor>(handle->getProc());
    if (!actor)
        return;

    sead::Matrix34f mtx;
    auto* model = mActor->getModel();
    if (model && !mBaseNode_s.isEmpty()) {
        const auto key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mBaseNode_s));
        if (key.isValid()) {
            owner->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
                &mtx, key.bone_index);
        } else {
            mtx = owner->getMtx();
        }
    } else {
        mtx = owner->getMtx();
    }

    const sead::Matrix33f base_rotation(mtx);
    sead::Vector3f dir;
    mActor->getMtx().getBase(dir, 2);
    dir.normalize();

    sead::Vector3f from = getIgniteOffset();
    from.mul(mtx);
    sead::Matrix33f rotation;
    rotation.makeR(getIgniteRotation());
    rotation.setMul(base_rotation, rotation);

    sead::Vector3f target = *mTargetPos_d;
    target.y += *mOffsetHeight_s;
    const f32 speed = *mIgniteSpeed_s;
    const f32 gravity = getIgniteGravity(actor);
    sead::Vector3f velocity;
    uking::ai::calcRandomizedLaunchVelocityTowardTarget(&velocity, &target, &from, &dir,
                                                        mDirMinAngle_s, mDirMaxAngle_s, speed,
                                                        gravity, *mMaxNoiseDist_s);

    sead::Vector3f angular_velocity = *mIgniteRotSpeed_s;
    angular_velocity.rotate(base_rotation);
    uking::ai::initCreatedActorTransformAndVelocity(handle, mActor, &from, &rotation, &velocity,
                                                    &angular_velocity);
}

ksys::act::BaseProcHandle* IgniteToTarget::getIgniteHandle() {
    return *mIgniteHandle_d;
}

const sead::Vector3f& IgniteToTarget::getIgniteOffset() {
    return *mIgniteOffset_s;
}

const sead::Vector3f& IgniteToTarget::getIgniteRotation() {
    return *mIgniteRotate_s;
}

f32 IgniteToTarget::getIgniteGravity(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);
    return gravity.y * (1.0f / 900.0f);
}

}  // namespace uking::action
