#include "Game/Actor/Action/actionForceEndPlayerSlow.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ForceEndPlayerSlow::ForceEndPlayerSlow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceEndPlayerSlow::~ForceEndPlayerSlow() = default;

bool ForceEndPlayerSlow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceEndPlayerSlow::oneShot_() {
    if (auto* vfr = ksys::VFR::instance()) {
        vfr->endSlowTime(0);
        vfr->endSlowTime(1);
        vfr->endSlowTime(2);
    }
    uking::ui::fadeSlowEffect();
    return true;
}

void ForceEndPlayerSlow::loadParams_() {}

}  // namespace uking::action
