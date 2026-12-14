#include "Game/Actor/AI/aiReturnFromReactionSelect.h"

#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

ReturnFromReactionSelect::ReturnFromReactionSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReturnFromReactionSelect::~ReturnFromReactionSelect() = default;

bool ReturnFromReactionSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ReturnFromReactionSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsEnableRetFromDamage_s && testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        changeChild("ダメージ復帰", params);
    } else if (*mIsEnableRetFromGuard_s && testRootAiFlag2(ksys::act::ai::RootAiFlag2::Guarding)) {
        changeChild("ガード復帰", params);
    } else if (*mIsEnableRetFromRebound_s &&
               testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        changeChild("弾かれ復帰", params);
    } else {
        changeChild("通常", params);
    }
}

void ReturnFromReactionSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (*mIsChangeToNormalByFinish_s && !isCurrentChild("通常"))
            changeChild("通常");
    } else {
        // Kept for its side effects: subclasses may override isChangeable().
        child->isChangeable();
    }
}

bool ReturnFromReactionSelect::isFinished() const {
    if (*mIsChangeToNormalByFinish_s) {
        if (!isCurrentChild("通常"))
            return false;
        return getCurrentChild()->isFinished();
    }
    return getCurrentChild()->isFinished();
}

bool ReturnFromReactionSelect::isFailed() const {
    if (ActionBase::isFailed())
        return true;
    return getCurrentChild()->isFailed();
}

void ReturnFromReactionSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ReturnFromReactionSelect::loadParams_() {
    getStaticParam(&mIsChangeToNormalByFinish_s, "IsChangeToNormalByFinish");
    getStaticParam(&mIsEnableRetFromDamage_s, "IsEnableRetFromDamage");
    getStaticParam(&mIsEnableRetFromGuard_s, "IsEnableRetFromGuard");
    getStaticParam(&mIsEnableRetFromRebound_s, "IsEnableRetFromRebound");
}

}  // namespace uking::ai
