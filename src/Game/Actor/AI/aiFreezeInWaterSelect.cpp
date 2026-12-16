#include "Game/Actor/AI/aiFreezeInWaterSelect.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

FreezeInWaterSelect::FreezeInWaterSelect(const InitArg& arg) : InWaterSelect(arg) {
    mTimer = {};
    mTimer.rate = -1.0f;
}

FreezeInWaterSelect::~FreezeInWaterSelect() = default;

// NON_MATCHING: codegen only - the two float operands are loaded in the opposite order and the
// comparison uses an equivalent condition code; the computed depth and result are identical.
void FreezeInWaterSelect::calc_() {
    if (isCurrentChild("凍結解除")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            setFinished();
            return;
        }

        mTimer.update();
        if (mTimer.value > sead::Mathf::epsilon())
            return;

        if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(getActor()))
            combat_actor->clearElementState(3);
        setFinished();
        return;
    }

    if (isCurrentChild("水上")) {
        f32 depth;
        if (mActor->getInWater())
            depth = mActor->getWaterSurfaceY() - mActor->getMtx().getTranslation().y;
        else
            depth = 0.0f;

        if (depth > *mInWaterDepth_s) {
            *mIsKeepFreeze_a = true;
            mTimer.reset(static_cast<f32>(*mIceBreakTime_s));
            changeChild("凍結解除");
            return;
        }
    }

    InWaterSelect::calc_();
}

void FreezeInWaterSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    InWaterSelect::enter_(params);
    *mIsKeepFreeze_a = false;
}

void FreezeInWaterSelect::leave_() {
    InWaterSelect::leave_();
    *mIsKeepFreeze_a = false;
}

bool FreezeInWaterSelect::isFinished() const {
    if (getCurrentChild()->isFinished())
        return true;
    if (isCurrentChild("凍結解除"))
        return mFlags.isOn(Flag::Finished);
    return false;
}

void FreezeInWaterSelect::loadParams_() {
    InWaterSelect::loadParams_();
    getStaticParam(&mIceBreakTime_s, "IceBreakTime");
    getAITreeVariable(&mIsKeepFreeze_a, "IsKeepFreeze");
}

}  // namespace uking::ai
