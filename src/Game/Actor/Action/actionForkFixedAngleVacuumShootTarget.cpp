#include "Game/Actor/Action/actionForkFixedAngleVacuumShootTarget.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkFixedAngleVacuumShootTarget::ForkFixedAngleVacuumShootTarget(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkFixedAngleVacuumShootTarget::~ForkFixedAngleVacuumShootTarget() = default;

bool ForkFixedAngleVacuumShootTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkFixedAngleVacuumShootTarget::enter_(ksys::act::ai::InlineParamPack*) {
    mFlags.set(Flag::Changeable);
}

void ForkFixedAngleVacuumShootTarget::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkFixedAngleVacuumShootTarget::loadParams_() {
    getStaticParam(&mShootSpeedMin_s, "ShootSpeedMin");
    getStaticParam(&mShootSpeedMax_s, "ShootSpeedMax");
    getStaticParam(&mAngle_s, "Angle");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mIsReuseBullet_s, "IsReuseBullet");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mPartsKey_s, "PartsKey");
    getStaticParam(&mShootOffset_s, "ShootOffset");
    getStaticParam(&mShootRotate_s, "ShootRotate");
    getStaticParam(&mShootRotSpeed_s, "ShootRotSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkFixedAngleVacuumShootTarget::calc_() {
    ksys::act::ai::Action::calc_();
}

void ForkFixedAngleVacuumShootTarget::calcShootVelocity(sead::Vector3f* velocity,
                                                        const sead::Vector3f& shoot_pos) {
    auto target = *mTargetPos_d;
    target.y += *mOffsetHeight_s;

    auto noise = sead::Vector3f::ez;
    const auto randomAngle = [] {
        return sead::GlobalRandom::instance()->getF32Range(-sead::Mathf::piHalf(),
                                                           sead::Mathf::piHalf());
    };
    ksys::util::rotateVectorX(&noise, randomAngle());
    ksys::util::rotateVectorY(&noise, randomAngle());
    noise *= *mMaxNoiseDist_s * sead::GlobalRandom::instance()->getF32();
    target += noise;

    sead::Vector3f displacement;
    displacement.setSub(target, shoot_pos);
    if (ai::calcFixedAngleShootVelocity(velocity, mActor, displacement, *mAngle_s,
                                        *mShootSpeedMax_s))
        return;

    sead::Vector3f dir{displacement.x, 0.0f, displacement.z};
    dir.normalize();
    const auto up = sead::Vector3f::ey;
    dir *= sead::Mathf::cos(*mAngle_s);
    dir += up * sead::Mathf::sin(*mAngle_s);
    dir.normalize();
    *velocity = dir * *mShootSpeedMin_s;
}

}  // namespace uking::action
