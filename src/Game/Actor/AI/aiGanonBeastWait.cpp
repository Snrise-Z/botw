#include "Game/Actor/AI/aiGanonBeastWait.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actEnemyAttackInterval.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GanonBeastWait::GanonBeastWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBeastWait::~GanonBeastWait() = default;

bool GanonBeastWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonBeastWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor) {
        auto* enemy = static_cast<uking::act::Enemy*>(mActor);
        enemy->mGlobalNoAtkTimer.reset(
            uking::act::getRandomAttackInterval(1.0f, &enemy->mAttackInterval));
    }

    mPrevIsWeakPointAppearMode = *mIsWeakPointAppearMode_a;
    changeChild("待機");
}

// NON_MATCHING: pure codegen difference. The inline parameter pack and the temporary child name
// strings are assigned stack slots sixteen bytes below the original's; the control flow, calls and
// stored values are identical.
void GanonBeastWait::calc_() {
    auto* child = getCurrentChild();

    if (!mIsWeakPointModeChangeSuspended &&
        mPrevIsWeakPointAppearMode != *mIsWeakPointAppearMode_a) {
        if (*mIsWeakPointAppearMode_a)
            changeChild("弱点露出");
        else
            changeChild("復帰");
        mPrevIsWeakPointAppearMode = *mIsWeakPointAppearMode_a;
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("レーザー発射") || isCurrentChild("復帰")) {
            if (mActor) {
                auto* enemy = static_cast<uking::act::Enemy*>(mActor);
                enemy->mGlobalNoAtkTimer.reset(
                    uking::act::getRandomAttackInterval(1.0f, &enemy->mAttackInterval));
            }
        }
        changeChild("待機");
        return;
    }

    if (!child->isChangeable() || isWeakPointAppearMode() || !isCurrentChild("待機"))
        return;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    if (enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*uking::ai::getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("レーザー発射", &pack);
    }
}

void GanonBeastWait::leave_() {
    uking::ai::setBoneControlNeckTargetOffset(mActor, sead::Vector3f(0.0f, 0.0f, 35.0f));
}

bool GanonBeastWait::isWeakPointAppearMode() const {
    return *mIsWeakPointAppearMode_a;
}

void GanonBeastWait::loadParams_() {
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
}

}  // namespace uking::ai
