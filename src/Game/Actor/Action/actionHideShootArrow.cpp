#include "Game/Actor/Action/actionHideShootArrow.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HideShootArrow::HideShootArrow(const InitArg& arg) : ShootArrow(arg) {}

HideShootArrow::~HideShootArrow() = default;

void HideShootArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootArrow::enter_(params);

    playAS(mShootStartASName_s.cstr(), false, 0, 0, -1.0f);
    mState = 0;
}

void HideShootArrow::leave_() {
    ShootArrow::leave_();
}

void HideShootArrow::loadParams_() {
    ShootArrow::loadParams_();
    getStaticParam(&mShootStartASName_s, "ShootStartASName");
    getStaticParam(&mShootASName_s, "ShootASName");
    getStaticParam(&mShootEndASName_s, "ShootEndASName");
    getStaticParam(&mLoopTime_s, "LoopTime");
}

void HideShootArrow::playShootAS() {}

void HideShootArrow::calc_() {
    switch (mState) {
    case 0: {
        auto* actor = mActor;
        const s32 weapon_idx = *mWeaponIdx_s;
        {
            uking::act::Weapon::ActionRequest request;
            request.action = 4;
            uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
        }

        if (isFinishedAS(0, 0)) {
            playAS(mShootASName_s.cstr(), false, 0, 0, -1.0f);
            mTimer.reset(*mLoopTime_s);
            mState = 1;
        }
        break;
    }

    case 1: {
        auto* actor = mActor;
        const s32 weapon_idx = *mWeaponIdx_s;
        {
            uking::act::Weapon::ActionRequest request;
            request.action = 4;
            uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
        }

        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            playAS(mShootEndASName_s.cstr(), false, 0, 0, -1.0f);
            mState = 2;
        }
        break;
    }

    case 2: {
        if (uking::ai::checkASTriggerEvent(mActor, 71, nullptr, 0, 0)) {
            sead::Vector3f pos;
            sead::Vector3f dir;
            if (calcShootTargetPos(&pos, &dir))
                shootArrow(&dir, &pos);
            else
                shootArrow(&dir, nullptr);
        }

        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
    }

    applyMoveReduceToCharacterController();
    applyAngVelReduceToCharacterController();
}

}  // namespace uking::action
