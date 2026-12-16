#include "Game/Actor/AI/aiGolemChemicalVanishedSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGolemChemicalController.h"

namespace uking::ai {

GolemChemicalVanishedSelect::GolemChemicalVanishedSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GolemChemicalVanishedSelect::~GolemChemicalVanishedSelect() = default;

bool GolemChemicalVanishedSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool GolemChemicalVanishedSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool GolemChemicalVanishedSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GolemChemicalVanishedSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base);
    if (uking::act::hasGolemPartChemicalVanished(controller))
        changeChild("ケミカル消失", params);
    else
        changeChild("通常", params);
}

void GolemChemicalVanishedSelect::calc_() {}

void GolemChemicalVanishedSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolemChemicalVanishedSelect::loadParams_() {
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

}  // namespace uking::ai
