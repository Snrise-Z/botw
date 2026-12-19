#include "Game/Actor/AI/aiTargetLastAttacker.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetLastAttacker::TargetLastAttacker(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetLastAttacker::~TargetLastAttacker() = default;

bool TargetLastAttacker::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetLastAttacker::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        pack.addActor(enemy->mInterestTargetLink, "TargetActor", -1);
    else
        pack.addActor(ksys::act::getDummyBaseProcLink(), "TargetActor", -1);
    changeChild("行動", &pack);
}

void TargetLastAttacker::calc_() {
    if (*mOnEnterOnly_s)
        return;

    // The original constructs the pack as well, so its links are still initialised and reset.
    ksys::act::ai::InlineParamPack pack;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    auto* child = getCurrentChild();
    if (enemy)
        child->setDynamicParam(enemy->mInterestTargetLink, "TargetActor");
    else
        child->setDynamicParam(ksys::act::getDummyBaseProcLink(), "TargetActor");
}

void TargetLastAttacker::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetLastAttacker::loadParams_() {
    getStaticParam(&mOnEnterOnly_s, "OnEnterOnly");
}

}  // namespace uking::ai
