#include "Game/Actor/Action/actionEventChangeShadowNearAndFar.h"

#include "KingSystem/Graphics/gfxShadowCascadeCtrl.h"
#include "KingSystem/Graphics/gfxSystem.h"

namespace uking::action {

EventChangeShadowNearAndFar::EventChangeShadowNearAndFar(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventChangeShadowNearAndFar::~EventChangeShadowNearAndFar() = default;

bool EventChangeShadowNearAndFar::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventChangeShadowNearAndFar::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventChangeShadowNearAndFar::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventChangeShadowNearAndFar::loadParams_() {
    getDynamicParam(&mManualNearValue_d, "ManualNearValue");
    getDynamicParam(&mManualFarValue_d, "ManualFarValue");
    getDynamicParam(&mIsNearSetManual_d, "IsNearSetManual");
    getDynamicParam(&mIsFarSetManual_d, "IsFarSetManual");
}

// NON_MATCHING: identical logic; clang schedules the manual value load after the flag update
// instead of before it. The checker resolves this function to gfxSystem.h (its first instruction
// is the inlined System::instance() below), so the note is duplicated there.
void EventChangeShadowNearAndFar::calc_() {
    auto* system = ksys::gfx::System::instance();
    if (!system)
        return;

    auto* ctrl = system->getShadowCascadeCtrl();
    if (!ctrl)
        return;

    if (*mIsNearSetManual_d) {
        ctrl->mFlags.set(ksys::gfx::ShadowCascadeCtrl::Flag::IsNearSetManual);
        ctrl->mManualNear = *mManualNearValue_d;
    }

    if (*mIsFarSetManual_d) {
        ctrl->mFlags.set(ksys::gfx::ShadowCascadeCtrl::Flag::IsFarSetManual);
        ctrl->mManualFar = *mManualFarValue_d;
    }
}

}  // namespace uking::action
