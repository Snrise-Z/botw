#include "Game/Actor/AI/aiTargetPosDirLRSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPosDirLRSelect::TargetPosDirLRSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetPosDirLRSelect::~TargetPosDirLRSelect() = default;

bool TargetPosDirLRSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool TargetPosDirLRSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetPosDirLRSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetPosDirLRSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    // Project the target position onto the actor's local x axis to tell whether it is to the
    // actor's left or right.
    const sead::Vector3f x_axis = mActor->getMtx().getBase(0);
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f target_pos = *mTargetPos_d;
    const f32 dot = x_axis.dot(target_pos - actor_pos);

    if (dot < 0.0f) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("右側", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("左側", &pack);
    }
}

void TargetPosDirLRSelect::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && child->isChangeable() &&
        *mIsCheckEveryFrame_s) {
        const bool isLeft = isCurrentChild("左側");
        // Project the target position onto the actor's local x axis to tell whether it is to the
        // actor's left or right.
        const sead::Vector3f x_axis = mActor->getMtx().getBase(0);
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const sead::Vector3f target_pos = *mTargetPos_d;
        const f32 dot = x_axis.dot(target_pos - actor_pos);

        if (isLeft) {
            if (dot < 0.0f) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("右側", &pack);
                return;
            }
        } else if (!(dot < 0.0f)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("左側", &pack);
            return;
        }
    }

    getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

void TargetPosDirLRSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetPosDirLRSelect::loadParams_() {
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
