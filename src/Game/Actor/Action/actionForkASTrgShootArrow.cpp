#include "Game/Actor/Action/actionForkASTrgShootArrow.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkASTrgShootArrow::ForkASTrgShootArrow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgShootArrow::~ForkASTrgShootArrow() = default;

bool ForkASTrgShootArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgShootArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasShot = false;
}

void ForkASTrgShootArrow::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkASTrgShootArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsEndState_s, "IsEndState");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkASTrgShootArrow::calc_() {
    if (ai::checkASTriggerEvent(mActor, 71, nullptr, *mTargetBone_s, *mSeqBank_s)) {
        sead::Vector3f origin;
        sead::Vector3f target_pos;
        if (calcTargetPosWithRandomOffset(&origin, &target_pos))
            shootArrow(&target_pos, &origin);
        else
            shootArrow(&target_pos, nullptr);
        mHasShot = true;
        switch (*mIsEndState_s) {
        case 1:
            mFlags.set(Flag::Changeable);
            break;
        case 2:
            setFinished();
            break;
        }
    } else if (!mHasShot) {
        ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, 4);
    }
}

// NON_MATCHING: Clang swaps the stack slots of the firing direction and camera test position,
// schedules the cross product differently and exchanges operands in the side normalization and
// origin addition. The two random draws, angle test and conditional origin write are unchanged.
bool ForkASTrgShootArrow::calcTargetPosWithRandomOffset(sead::Vector3f* origin,
                                                        sead::Vector3f* target_pos) {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f shoot_dir;
    getShootDir(&shoot_dir);

    const auto target = *mTargetPos_d;
    const sead::Vector2f to_target{target.x - pos.x, target.z - pos.z};
    sead::Vector3f target_dir{to_target.x, 0.0f, to_target.y};
    const f32 distance = target_dir.normalize();
    auto side_dir = target_dir.cross(sead::Vector3f::ey);
    side_dir.normalize();

    f32 offset_min = *mOffsetRangeMin_s;
    f32 offset_max = *mOffsetRangeMax_s;
    const f32 scale = distance * *mOffsetRateByDist_s + 1.0f;
    offset_min *= scale;
    offset_max *= scale;
    if (distance >= 40.0f)
        offset_min = sead::Mathf::clampMin(offset_min, *mOffsetRangeMinOutOfScreen_s);
    if (!cam::isInCameraFrustum(mActor->getMtx().getTranslation())) {
        offset_min = *mOffsetRangeMinOutOfScreen_s;
        offset_max = *mOffsetRangeMaxOutOfScreen_s;
    }

    const f32 offset =
        offset_min + (offset_max - offset_min) * sead::GlobalRandom::instance()->getF32();
    side_dir *= offset;
    side_dir *= s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;

    auto aim = pos + shoot_dir * to_target.length();
    aim.y = target.y;
    const auto start = pos + sead::Vector3f::ey;
    *target_pos = aim + side_dir;

    auto diff = *target_pos - start;
    if (diff.y < 0.0f) {
        const f32 height = diff.y;
        diff.y = 0.0f;
        const f32 horizontal_dist = diff.length();
        const f32 angle = sead::Mathf::atan2(sead::Mathf::abs(height), horizontal_dist);
        if (angle >= sead::Mathf::deg2rad(30.0f)) {
            *origin = shoot_dir * 2.5f + start;
            return true;
        }
    }
    return false;
}

void ForkASTrgShootArrow::getShootDir(sead::Vector3f* dir) {
    mActor->getMtx().getBase(*dir, 2);
}

void ForkASTrgShootArrow::shootArrow(const sead::Vector3f* target_pos,
                                     const sead::Vector3f* origin) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->incrementShotArrowCount();

    ai::requestEquippedWeaponShootArrow(mActor, *mWeaponIdx_s, target_pos, 0, origin, nullptr,
                                        1.0f);
}

}  // namespace uking::action
