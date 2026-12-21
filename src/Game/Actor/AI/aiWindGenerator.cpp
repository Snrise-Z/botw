#include "Game/Actor/AI/aiWindGenerator.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Messages that tell a wind generator to stop or to start controlling the wind.
static constexpr u32 cMessageTypeStopWind = 0x03000003;
static constexpr u32 cMessageTypeStartWind = 0x03000004;

WindGenerator::WindGenerator(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool WindGenerator::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WindGenerator::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    if (!actor->hasPlacementLinkForBasicSig())
        changeToWindControl();
    else if (actor->checkBasicSig())
        changeToWindControl();
    else
        changeToWait();
}

void WindGenerator::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();
    if (!actor->hasPlacementLinkForBasicSig())
        return;

    if (isCurrentChild("待機") && child->isChangeable() && actor->checkBasicSig()) {
        changeToWindControl();
        return;
    }

    if (isCurrentChild("風制御") && child->isFinished())
        changeToWait();
}

void WindGenerator::changeToWait() {
    changeChild("待機");
}

void WindGenerator::changeToWindControl() {
    // The original constructs the child's parameter pack here even though it does not pass any
    // parameters to the child.
    ksys::act::ai::InlineParamPack params;
    changeChild("風制御");
}

bool WindGenerator::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cMessageTypeStopWind) {
        if (isCurrentChild("待機"))
            return false;
        changeToWait();
        return true;
    }

    if (message.getType().value == cMessageTypeStartWind) {
        if (getActor()->hasPlacementLinkForBasicSig())
            return false;
        if (!isCurrentChild("待機"))
            return false;
        changeToWindControl();
        return true;
    }

    return false;
}

void WindGenerator::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WindGenerator::loadParams_() {}

}  // namespace uking::ai
