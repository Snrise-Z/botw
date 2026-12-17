#include "Game/Actor/AI/aiRangeSelectAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

RangeSelectAction::RangeSelectAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RangeSelectAction::~RangeSelectAction() = default;

bool RangeSelectAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RangeSelectAction::enter_(ksys::act::ai::InlineParamPack* params) {
    selectActionByDistance();
}

void RangeSelectAction::calc_() {
    auto* child = getCurrentChild();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (!*mIsSelectEveryFrame_s)
        return;

    selectActionByDistance();
}

void RangeSelectAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RangeSelectAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsSelectEveryFrame_s, "IsSelectEveryFrame");
    getStaticParam(&mIsRangeXZ_s, "IsRangeXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool RangeSelectAction::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool RangeSelectAction::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

f32 RangeSelectAction::getDistanceToTargetPos() const {
    const bool is_range_xz = *mIsRangeXZ_s;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f& target_pos = *mTargetPos_d;

    if (is_range_xz) {
        const f32 dx = actor_pos.x - target_pos.x;
        const f32 dz = actor_pos.z - target_pos.z;
        return sead::Mathf::sqrt(dx * dx + dz * dz);
    }

    const f32 dx = actor_pos.x - target_pos.x;
    const f32 dy = actor_pos.y - target_pos.y;
    const f32 dz = actor_pos.z - target_pos.z;
    return sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
}

f32 RangeSelectAction::getWeaponReachDist() const {
    return uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

}  // namespace uking::ai
