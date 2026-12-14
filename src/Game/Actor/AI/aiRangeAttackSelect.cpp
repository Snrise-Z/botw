#include "Game/Actor/AI/aiRangeAttackSelect.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler schedules the stores of the zero-initialized
// members and of the damage callback's vtable pointer in a different order and keeps a different
// number of pointers live across them; the fields that are initialized and their values are the
// same.
RangeAttackSelect::RangeAttackSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RangeAttackSelect::~RangeAttackSelect() = default;

bool RangeAttackSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool RangeAttackSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

void RangeAttackSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsIgnoreSmallHit_s)
        uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);

    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_z = mActor->getMtx().m[2][3];
    const f32 dx = actor_x - mTargetPos_d->x;
    const f32 dz = actor_z - mTargetPos_d->z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    if (dist >= *mRangeDist_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ外", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("レンジ内", &pack);
    }
}

void RangeAttackSelect::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (getCurrentChild()->isFinished()) {
        setFinished();
    } else if (getCurrentChild()->isFailed()) {
        setFailed();
    }
}

void RangeAttackSelect::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
}

void RangeAttackSelect::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRangeDist_s, "RangeDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
}

}  // namespace uking::ai
