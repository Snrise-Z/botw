#include "Game/Actor/AI/aiDuckRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DuckRoot::DuckRoot(const InitArg& arg) : PreyRoot(arg) {}

DuckRoot::~DuckRoot() = default;

bool DuckRoot::init_(sead::Heap* heap) {
    return PreyRoot::init_(heap);
}

void DuckRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyRoot::enter_(params);
}

void DuckRoot::leave_() {
    PreyRoot::leave_();
}

void DuckRoot::loadParams_() {
    PreyRoot::loadParams_();
}

void DuckRoot::calc_() {
    if (mFallDeltaY < -3.0f) {
        if (isInDeepWater())
            fadeoutDelete();
    }

    PreyRoot::calc_();
}

bool DuckRoot::isInDeepWater() const {
    return PreyRoot::isInDeepWater();
}

bool DuckRoot::shouldChangeToInWaterAction() {
    if (isCurrentChild("滝接触"))
        return false;

    return PreyRoot::shouldChangeToInWaterAction();
}

bool DuckRoot::shouldChangeToFall() {
    if (isCurrentChild("滝接触"))
        return false;

    return PreyRoot::shouldChangeToFall();
}

void DuckRoot::updateStateTransition() {
    if (isCurrentChild("滝接触"))
        return;

    if (isCurrentChild("リアクション") || !isInWaterMaybe()) {
        PreyRoot::updateStateTransition();
        return;
    }

    if (mActor->isDeletedOrDeleting())
        return;

    changeToWaterfallContactChild();
}

void DuckRoot::changeToNormalAction() {
    PreyRoot::changeToNormalAction();
}

void DuckRoot::changeToWaterfallContactChild() {
    resetFallState();

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("滝接触", &pack);
}

}  // namespace uking::ai
