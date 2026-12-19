#include "Game/Actor/Action/actionForkASTrgGolemChemicalReset.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGolemChemicalController.h"

namespace uking::action {

ForkASTrgGolemChemicalReset::ForkASTrgGolemChemicalReset(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkASTrgGolemChemicalReset::~ForkASTrgGolemChemicalReset() = default;

bool ForkASTrgGolemChemicalReset::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgGolemChemicalReset::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkASTrgGolemChemicalReset::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkASTrgGolemChemicalReset::loadParams_() {
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

void ForkASTrgGolemChemicalReset::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 0x47, nullptr, 0, 0)) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
        auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base);
        if (controller != nullptr && controller->mParts.size() >= 1) {
            for (s32 i = 0; i < controller->mParts.size(); ++i)
                controller->mParts[i].reset();
        }
    }
}

}  // namespace uking::action
