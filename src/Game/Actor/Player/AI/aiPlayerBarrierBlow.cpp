#include "Game/Actor/Player/AI/aiPlayerBarrierBlow.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PlayerBarrierBlow::PlayerBarrierBlow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PlayerBarrierBlow::~PlayerBarrierBlow() = default;

bool PlayerBarrierBlow::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerBarrierBlow::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("吹き飛び");
}

void PlayerBarrierBlow::calc_() {
    if (handlePendingChildChange())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("吹き飛び")) {
            mTimer.reset(*mBlowRagdollTime_s);

            ksys::act::ai::InlineParamPack child_params;
            child_params.addBool(false, "IsAddImpulse", -1);
            child_params.addFloat(0.0f, "InitAddLinearImpulse", -1);
            child_params.addFloat(0.0f, "InitAddRollImpulse", -1);
            changeChild("ラグドール", &child_params);
            return;
        }
    }

    if (isCurrentChild("ラグドール")) {
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
        else
            mTimer.update();
    }
}

void PlayerBarrierBlow::leave_() {
    static_cast<uking::act::Player*>(mActor)->rotateUpToDirection({0.0f, 1.0f, 0.0f}, 2.0f);
}

void PlayerBarrierBlow::loadParams_() {
    getStaticParam(&mBlowRagdollTime_s, "BlowRagdollTime");
}

bool PlayerBarrierBlow::isChangeable() const {
    return false;
}

}  // namespace uking::ai
