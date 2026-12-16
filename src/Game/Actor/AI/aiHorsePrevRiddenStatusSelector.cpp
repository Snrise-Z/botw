#include "Game/Actor/AI/aiHorsePrevRiddenStatusSelector.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorsePrevRiddenStatusSelector::HorsePrevRiddenStatusSelector(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

HorsePrevRiddenStatusSelector::~HorsePrevRiddenStatusSelector() = default;

bool HorsePrevRiddenStatusSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorsePrevRiddenStatusSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    selectRiderTypeChild(params);
}

// NON_MATCHING: pure codegen difference. The switch value is kept in a register instead of being
// spilled to a stack slot, so the frame is slightly smaller; the selected child and the calls
// made are identical.
void HorsePrevRiddenStatusSelector::selectRiderTypeChild(ksys::act::ai::InlineParamPack* params) {
    if (auto* rideable = mActor->getRideable()) {
        const u32 applied_ride_state = rideable->getProcLink().mAppliedRideState;
        switch (applied_ride_state) {
        case 1:
            if (!isCurrentChild("プレイヤー騎乗"))
                changeChild("プレイヤー騎乗", params);
            return;
        case 2:
            if (!isCurrentChild("敵騎乗"))
                changeChild("敵騎乗", params);
            return;
        case 3:
            if (!isCurrentChild("NPC騎乗"))
                changeChild("NPC騎乗", params);
            return;
        default:
            break;
        }
    }

    if (!isCurrentChild("騎乗無し"))
        changeChild("騎乗無し", params);
}

void HorsePrevRiddenStatusSelector::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;

    if (child->isChangeable())
        selectRiderTypeChild(nullptr);
}

void HorsePrevRiddenStatusSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorsePrevRiddenStatusSelector::loadParams_() {}

}  // namespace uking::ai
