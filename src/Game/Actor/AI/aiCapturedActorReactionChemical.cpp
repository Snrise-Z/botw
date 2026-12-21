#include "Game/Actor/AI/aiCapturedActorReactionChemical.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

// Element states the captured actor can be in. These match the indices used by the
// generic damage reaction AI as well.
constexpr u32 FrozenElementState = 3;
constexpr u32 ElectricElementState = 4;

}  // namespace

CapturedActorReactionChemical::CapturedActorReactionChemical(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

CapturedActorReactionChemical::~CapturedActorReactionChemical() = default;

bool CapturedActorReactionChemical::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CapturedActorReactionChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto is_in_element_state = [this](u32 state) {
        auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(mActor);
        return dynamic_actor && dynamic_actor->hasElementState(state);
    };

    if (is_in_element_state(FrozenElementState)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild("凍結", &pack);
    } else if (is_in_element_state(ElectricElementState)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild("感電", &pack);
    } else {
        changeChild("通常", nullptr);
    }
}

void CapturedActorReactionChemical::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CapturedActorReactionChemical::calc_() {
    const auto is_in_element_state = [this](u32 state) {
        auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(mActor);
        return dynamic_actor && dynamic_actor->hasElementState(state);
    };

    if (is_in_element_state(FrozenElementState)) {
        if (!*mOnEnterOnly_s && !isCurrentChild("凍結")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "IsEnableThrowOffAttack", -1);
            changeChild("凍結", &pack);
            return;
        }
    } else if (is_in_element_state(ElectricElementState)) {
        if (!*mOnEnterOnly_s && !isCurrentChild("感電")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "IsEnableThrowOffAttack", -1);
            changeChild("感電", &pack);
            return;
        }
    } else if (!isCurrentChild("通常")) {
        changeChild("通常", nullptr);
        return;
    }

    // The actor is already reacting; once the reaction child has finished, fall back to normal.
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("通常", nullptr);
}

void CapturedActorReactionChemical::loadParams_() {
    getStaticParam(&mOnEnterOnly_s, "OnEnterOnly");
}

}  // namespace uking::ai
