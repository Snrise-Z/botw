#include "Game/Actor/Action/actionHorseRideShoot.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideShoot::HorseRideShoot(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideShoot::~HorseRideShoot() = default;

bool HorseRideShoot::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
}

void HorseRideShoot::leave_() {
    uking::ai::clearBoneControlNeckOnlyLookAtMaybe(mActor);
    clearBoneControlLookAtAndPosFlag(this);
    HorseRideBase::leave_();
}

void HorseRideShoot::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideShoot::calc_() {
    HorseRideBase::calc_();
}

// NON_MATCHING: different vector register allocation reorders the target Z loads and computes
// the Y component of the cross product first. Both random draws remain in the same order.
void HorseRideShoot::calcShootTargetPosWithRandomSideOffset(sead::Vector3f* out) {
    if (!out)
        return;

    sead::Vector3f direction = *mTargetPos_d - mActor->getMtx().getTranslation();
    const f32 distance = direction.normalize();
    sead::Vector3f side = direction.cross(sead::Vector3f::ey);

    f32 offset_min = *mOffsetRangeMin_s;
    f32 offset_max = *mOffsetRangeMax_s;
    if (!cam::isInCameraFrustum(mActor->getMtx().getTranslation())) {
        offset_min = *mOffsetRangeMinOutOfScreen_s;
        offset_max = *mOffsetRangeMaxOutOfScreen_s;
    } else {
        const f32 rate = distance * *mOffsetRateByDist_s;
        offset_min *= rate;
        offset_max *= rate;
    }

    const f32 offset =
        offset_min + (offset_max - offset_min) * sead::GlobalRandom::instance()->getF32();
    const f32 sign = static_cast<f32>(s32(sead::GlobalRandom::instance()->getU32() & 2) - 1);
    side *= sign * offset;
    *out = *mTargetPos_d + side;
}

}  // namespace uking::action
