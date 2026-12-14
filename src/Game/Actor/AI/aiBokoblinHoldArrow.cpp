#include "Game/Actor/AI/aiBokoblinHoldArrow.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

BokoblinHoldArrow::BokoblinHoldArrow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinHoldArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f target_pos = *mTargetPos_d;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("溜め", &pack);
}

void BokoblinHoldArrow::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("溜め")) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
                return;
            }
        } else if (isCurrentChild("発射")) {
            setFinished();
            return;
        }
    }

    if (!isCurrentChild("溜め"))
        return;
    if (!getCurrentChild()->isChangeable())
        return;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        if (enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon() ||
            canBackSwiftAttack(999.0f, 1.7453293f, enemy)) {
            const sead::Vector3f target_pos = *mTargetPos_d;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("発射", &pack);
        }
    }
}

bool BokoblinHoldArrow::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool BokoblinHoldArrow::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!getCurrentChild()->isFinished())
        return false;
    return isCurrentChild("発射");
}

void BokoblinHoldArrow::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
