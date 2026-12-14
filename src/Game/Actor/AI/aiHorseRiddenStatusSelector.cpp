#include "Game/Actor/AI/aiHorseRiddenStatusSelector.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRiddenStatusSelector::HorseRiddenStatusSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRiddenStatusSelector::~HorseRiddenStatusSelector() = default;

bool HorseRiddenStatusSelector::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool HorseRiddenStatusSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool HorseRiddenStatusSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseRiddenStatusSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToRiderChild(params);
}

void HorseRiddenStatusSelector::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;

    if (child->isChangeable())
        changeToRiderChild(nullptr);
}

void HorseRiddenStatusSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRiddenStatusSelector::loadParams_() {}

// NON_MATCHING: pure codegen difference. This build narrows the masked ride state to a byte load,
// while the original loads the full word, masks it and keeps the result in a stack slot; the child
// that is selected and the calls made are identical.
void HorseRiddenStatusSelector::changeToRiderChild(ksys::act::ai::InlineParamPack* params) {
    if (auto* rider_link = mActor->getRiderLink()) {
        const u32 ride_state = rider_link->mRideState;
        switch (ride_state & 0xff) {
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

}  // namespace uking::ai
