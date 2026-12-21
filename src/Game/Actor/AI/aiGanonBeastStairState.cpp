#include "Game/Actor/AI/aiGanonBeastStairState.h"

#include "Game/Actor/actGanonBeast.h"

namespace uking::ai {

GanonBeastStairState::GanonBeastStairState(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBeastStairState::~GanonBeastStairState() = default;

bool GanonBeastStairState::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The phase switch is lowered as a comparison chain instead
// of a jump table; the child selected for each phase is identical.
void GanonBeastStairState::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 phase = uking::act::getGanonBeastPhaseFromLife(mActor);
    mPhase = phase;

    switch (phase) {
    default:
    case 0:
        changeChild("段階１", params);
        break;
    case 1:
        changeChild("段階２", params);
        break;
    case 2:
        changeChild("段階３", params);
        break;
    case 3:
        changeChild("段階４", params);
        break;
    }
}

// NON_MATCHING: pure codegen difference. The phase switch is lowered as a comparison chain instead
// of a jump table and its cases are laid out in a different order; the child checks and changes are
// identical.
void GanonBeastStairState::calc_() {
    const s32 phase = uking::act::getGanonBeastPhaseFromLife(mActor);
    if (phase != mPhase) {
        mPhase = phase;

        switch (phase) {
        default:
        case 0:
            if (!isCurrentChild("段階１"))
                changeChild("段階１");
            break;
        case 1:
            if (!isCurrentChild("段階２"))
                changeChild("段階２");
            break;
        case 2:
            if (!isCurrentChild("段階３"))
                changeChild("段階３");
            break;
        case 3:
            if (!isCurrentChild("段階４"))
                changeChild("段階４");
            break;
        }
    }

    mPhase = uking::act::getGanonBeastPhaseFromLife(mActor);
}

void GanonBeastStairState::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonBeastStairState::loadParams_() {}

}  // namespace uking::ai
