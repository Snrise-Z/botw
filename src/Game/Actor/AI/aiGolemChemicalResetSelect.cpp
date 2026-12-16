#include "Game/Actor/AI/aiGolemChemicalResetSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGolemChemicalController.h"

namespace uking::ai {

GolemChemicalResetSelect::GolemChemicalResetSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GolemChemicalResetSelect::~GolemChemicalResetSelect() = default;

bool GolemChemicalResetSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!isCurrentChild("通常"))
        return false;
    return getCurrentChild()->isFailed();
}

bool GolemChemicalResetSelect::isFinished() const {
    if (!isCurrentChild("通常"))
        return false;
    return getCurrentChild()->isFinished();
}

bool GolemChemicalResetSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GolemChemicalResetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base);
    if (controller != nullptr && controller->mParts.size() >= 1 &&
        controller->mParts[0].mState == 4)
        changeChild("ケミカル復帰", params);
    else
        changeChild("通常", params);
}

void GolemChemicalResetSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ケミカル復帰"))
            changeChild("通常", nullptr);
        return;
    }

    child->isChangeable();
}

void GolemChemicalResetSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolemChemicalResetSelect::loadParams_() {
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

}  // namespace uking::ai
