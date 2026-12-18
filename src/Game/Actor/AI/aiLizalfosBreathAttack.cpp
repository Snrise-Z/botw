#include "Game/Actor/AI/aiLizalfosBreathAttack.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LizalfosBreathAttack::LizalfosBreathAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LizalfosBreathAttack::~LizalfosBreathAttack() = default;

void LizalfosBreathAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(0.0f, 1.0f);
    changeChild("ブレス攻撃");
}

void LizalfosBreathAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LizalfosBreathAttack::loadParams_() {
    getStaticParam(&mMinAttackTimeForTired_s, "MinAttackTimeForTired");
    getStaticParam(&mMinTiredTime_s, "MinTiredTime");
    getStaticParam(&mTiredTimeRate_s, "TiredTimeRate");
}

void LizalfosBreathAttack::calc_() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("ブレス攻撃")) {
        if (getCurrentChild()->isFailed()) {
            setFailed();
        } else if (mTimer.value >= static_cast<f32>(*mMinAttackTimeForTired_s)) {
            changeToTireChild();
        } else {
            setFinished();
        }
        return;
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // The action ends with the result of the "疲れる" (tired) child.
        if (isCurrentChild("疲れる")) {
            if (getCurrentChild()->isFailed())
                setFailed();
            else
                setFinished();
            return;
        }
    }

    if (isCurrentChild("ブレス攻撃"))
        mTimer.update();
}

void LizalfosBreathAttack::changeToTireChild() {
    const s32 elapsed =
        sead::Mathi::max(static_cast<s32>(mTimer.value) - *mMinAttackTimeForTired_s, 0);
    const s32 action_time =
        static_cast<s32>(*mTiredTimeRate_s * static_cast<f32>(elapsed)) + *mMinTiredTime_s;

    ksys::act::ai::InlineParamPack pack;
    pack.addInt(action_time, "DynFirstActionTime", -1);
    pack.addInt(0, "DynSecondActionTime", -1);
    pack.addInt(0, "DynAllActionTime", -1);
    changeChild("疲れる", &pack);
}

}  // namespace uking::ai
