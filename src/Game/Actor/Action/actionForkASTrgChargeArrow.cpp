#include "Game/Actor/Action/actionForkASTrgChargeArrow.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

ForkASTrgChargeArrow::ForkASTrgChargeArrow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgChargeArrow::~ForkASTrgChargeArrow() = default;

bool ForkASTrgChargeArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgChargeArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsCharging = 0;
}

void ForkASTrgChargeArrow::leave_() {
    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void ForkASTrgChargeArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsEndState_s, "IsEndState");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

// NON_MATCHING: the two *mIsEndState_s tests are laid out in the opposite order (the compiler
// tests ==1 before ==2), so the setFinished and set Changeable blocks are swapped; the calls,
// values and branches are identical.
void ForkASTrgChargeArrow::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 55, nullptr, *mTargetBone_s, *mSeqBank_s)) {
        mIsCharging = 1;
        if (*mIsEndState_s == 2)
            setFinished();
        else if (*mIsEndState_s == 1)
            mFlags.set(Flag::Changeable);
    }

    if (mIsCharging != 1)
        return;

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

}  // namespace uking::action
