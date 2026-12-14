#include "Game/Actor/Action/actionHorseRideArrowReload.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

HorseRideArrowReload::HorseRideArrowReload(const InitArg& arg) : HorseRideBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
HorseRideArrowReload::~HorseRideArrowReload() {
    mASName_s.~SafeStringBase();
}

bool HorseRideArrowReload::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideArrowReload::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    setASAndSyncSecondSlot(this, mASName_s.cstr(), true);

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HorseRideArrowReload::leave_() {
    HorseRideBase::leave_();
    clearBoneControlLookAtAndPosFlag(this);

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HorseRideArrowReload::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideArrowReload::calc_() {
    HorseRideBase::calc_();

    {
        auto* actor = mActor;
        const s32 weapon_idx = *mWeaponIdx_s;
        uking::act::Weapon::ActionRequest request;
        request.action = 4;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    setBoneControlLookAtPosFlag(this, mTargetPos_d);
    if (isFinishedParamAS(this))
        setFinished();
}

}  // namespace uking::action
