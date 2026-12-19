#include "Game/Actor/Action/actionWaterFloatIgniteToTarget.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadBitUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

WaterFloatIgniteToTarget::WaterFloatIgniteToTarget(const InitArg& arg)
    : OneTimeWaterFloatStopASPlay(arg) {}

WaterFloatIgniteToTarget::~WaterFloatIgniteToTarget() = default;

bool WaterFloatIgniteToTarget::init_(sead::Heap* heap) {
    return OneTimeWaterFloatStopASPlay::init_(heap);
}

void WaterFloatIgniteToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    OneTimeWaterFloatStopASPlay::enter_(params);
}

void WaterFloatIgniteToTarget::leave_() {
    OneTimeWaterFloatStopASPlay::leave_();
}

void WaterFloatIgniteToTarget::loadParams_() {
    OneTimeWaterFloatStopASPlay::loadParams_();
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

void WaterFloatIgniteToTarget::calc_() {
    OneTimeWaterFloatStopASPlay::calc_();

    if (mActor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::isEntryState, 0,
                                                    true))
        launchCreatedActorTowardTarget(*mIgniteHandle_d);
}

// NON_MATCHING: codegen only. The two halves of the bone access key validity check are tested in
// the opposite order and the floating-point temporaries of the launch transform are assigned to
// different registers and stack slots, so the frame of this build is 16 bytes smaller. The values
// computed, the order of the calls and the arguments passed are identical.
void WaterFloatIgniteToTarget::launchCreatedActorTowardTarget(ksys::act::BaseProcHandle* handle) {
    if (!handle)
        return;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(handle->getProc());
    if (!actor)
        return;

    // The launch transform is relative to the bone named mBaseNode_s; the actor's own transform is
    // used when the actor has no such bone.
    sead::Matrix34f mtx;
    auto* model = mActor->getModel();
    if (model && !mBaseNode_s.isEmpty()) {
        const auto bone_key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mBaseNode_s));
        if (bone_key.isValid()) {
            model->getUnits()[bone_key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
                &mtx, bone_key.bone_index);
        } else {
            mtx = mActor->getMtx();
        }
    } else {
        mtx = mActor->getMtx();
    }

    sead::Vector3f dir = mActor->getMtx().getBase(2);
    dir.normalize();

    sead::Vector3f from = *mIgniteOffset_s;
    from.mul(mtx);

    // The launch rotation is the actor's own rotation with the configured angles applied on top.
    sead::Matrix33f rot;
    rot.makeR(*mIgniteRotate_s);
    rot.setMul(mtx, rot);

    sead::Vector3f target = *mTargetPos_d;
    target.y += *mOffsetHeight_s;

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);

    sead::Vector3f velocity;
    uking::ai::calcRandomizedLaunchVelocityTowardTarget(
        &velocity, &target, &from, &dir, mDirMinAngle_s, mDirMaxAngle_s, *mIgniteSpeed_s,
        gravity.y * 0.0011111111f, *mMaxNoiseDist_s);

    sead::Vector3f ang_vel = *mIgniteRotSpeed_s;
    ang_vel.rotate(mtx);

    uking::ai::initCreatedActorTransformAndVelocity(handle, mActor, &from, &rot, &velocity,
                                                    &ang_vel);
}

}  // namespace uking::action
