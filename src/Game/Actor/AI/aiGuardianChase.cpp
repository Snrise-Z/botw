#include "Game/Actor/AI/aiGuardianChase.h"

#include "Game/Actor/actGuardian.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GuardianChase::GuardianChase(const InitArg& arg) : GuardianAI(arg) {}

GuardianChase::~GuardianChase() = default;

bool GuardianChase::init_(sead::Heap* heap) {
    return GuardianAI::init_(heap);
}

void GuardianChase::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianAI::enter_(params);

    if (isTargetInFightRange())
        changeChild("戦闘", nullptr);
    else
        changeChild("移動", nullptr);
}

void GuardianChase::calc_() {
    GuardianAI::calc_();

    auto* guardian = static_cast<uking::act::Guardian*>(getGuardian());
    if (!guardian) {
        setFailed();
        return;
    }

    const f32 chase_range = *mChaseRange_m;

    // The target is too far from the Guardian's home position to be chased there.
    if (guardian->mTargetToHomeDistSq > chase_range * chase_range) {
        sead::Vector3f home_pos;
        guardian->getHomePos(&home_pos);

        // Clamp the chase target to the edge of the chase range.
        sead::Vector3f dir = guardian->getTargetInfo().mPosition - home_pos;
        dir.normalize();
        const sead::Vector3f target_pos = home_pos + dir * chase_range;

        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed() || !isCurrentChild("範囲外")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "DynTargetPos", -1);
            pack.addVec3(mActor->getMtx().getTranslation(), "DynStartPos", -1);
            changeChild("範囲外", &pack);
        } else {
            child->setDynamicParam(target_pos, "DynTargetPos");
        }
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回避")) {
            if (isTargetInFightRange())
                changeChild("戦闘", nullptr);
            else
                changeChild("移動", nullptr);
        } else if (isCurrentChild("戦闘")) {
            if (child->isFinished())
                setFinished();
            else
                changeChild("移動", nullptr);
        } else if (isCurrentChild("移動")) {
            if (child->isFinished())
                changeChild("戦闘", nullptr);
            else
                setFailed();
        }
    } else {
        // The original queries this without using the result.
        child->isChangeable();
    }
}

void GuardianChase::leave_() {
    GuardianAI::leave_();
}

void GuardianChase::loadParams_() {
    GuardianAI::loadParams_();
    getMapUnitParam(&mChaseRange_m, "ChaseRange");
}

}  // namespace uking::ai
