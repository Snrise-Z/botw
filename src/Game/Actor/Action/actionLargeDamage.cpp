#include "Game/Actor/Action/actionLargeDamage.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LargeDamage::LargeDamage(const InitArg& arg) : ActionEx(arg) {}

LargeDamage::~LargeDamage() = default;

void LargeDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("LargeDamage", false, 0, 0, -1.0f);

    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    uking::ai::getDamageImpactDirOrBackwardMaybe(&mImpactDir, mActor, damage_mgr);

    if (auto* cc = mActor->getCharacterController())
        cc->setGravityEnabled(true);

    mSpeedVFR.value = mSpeedVFR.prev_value = 0.5f;
    mTimer.reset(static_cast<f32>(*mActionTime_s), -1.0f);
    mState = 0;
}

void LargeDamage::leave_() {
    ActionEx::leave_();
}

void LargeDamage::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
}

bool LargeDamage::isChangeable() const {
    return mState == 1;
}

void LargeDamage::calc_() {
    switch (mState) {
    case 0: {
        auto* cc = mActor->getCharacterController();
        if (!cc)
            return;

        mTimer.update();

        if (mTimer.value <= sead::Mathf::epsilon()) {
            mSpeedVFR *= 0.0f;
            mSpeedVFR.updateStats();

            playAS("GetUp", false, 0, 0, -1.0f);
            cc->setGravityEnabled(true);
            uking::act::dampCharacterControllerAngularVelocity(cc, 0.0f);
            ++mState;
        } else {
            uking::act::dampCharacterControllerAngularVelocity(cc, 0.85f);
            mSpeedVFR *= 0.9f;
            mSpeedVFR.updateStats();
        }

        uking::act::setCharacterControllerFrontDir(cc, mImpactDir);
        cc->setSpeed(mSpeedVFR.value * 30.0f);
        break;
    }
    case 1:
        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
}

}  // namespace uking::action
