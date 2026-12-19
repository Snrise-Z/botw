#include "Game/Actor/AI/aiJumpAttack.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

JumpAttack::JumpAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool JumpAttack::isFinished() const {
    if (ActionBase::isFinished())
        return true;

    if (!isCurrentChild("攻撃"))
        return false;

    return getCurrentChild()->isFinished();
}

void JumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("攻撃準備", &pack);
}

void JumpAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("攻撃")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("攻撃", &pack);
        } else {
            setFinished();
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void JumpAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void JumpAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
