#include "Game/Actor/AI/aiLastBossDemoWarpMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastBossDemoWarpMove::LastBossDemoWarpMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossDemoWarpMove::~LastBossDemoWarpMove() = default;

bool LastBossDemoWarpMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossDemoWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToWarpDisappear();
    clearBoneControlLookAt(mActor);
}

void LastBossDemoWarpMove::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ワープ消失"))
            changeToWarpMove();
        else if (isCurrentChild("ワープ移動"))
            setFinished();
    }
}

void LastBossDemoWarpMove::changeToWarpDisappear() {
    ksys::act::ai::InlineParamPack params;
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ消失", &params);
}

void LastBossDemoWarpMove::changeToWarpMove() {
    changeChild("ワープ移動");
}

void LastBossDemoWarpMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LastBossDemoWarpMove::loadParams_() {}

}  // namespace uking::ai
