#include "Game/Actor/Action/actionBackStep.h"

namespace uking::action {

BackStep::BackStep(const InitArg& arg) : BackStepBase(arg) {}

void BackStep::playStartAS() {
    playAS("BackStepStart", false, 0, 0, -1.0f);
}

void BackStep::playLoopAS() {
    playAS("BackStep", false, 0, 0, -1.0f);
}

void BackStep::playPreLandAS() {
    playAS("BackStepPreLand", false, 0, 0, -1.0f);
}

void BackStep::playEndAS() {
    playAS("BackStepEnd", false, 0, 0, -1.0f);
}

}  // namespace uking::action
