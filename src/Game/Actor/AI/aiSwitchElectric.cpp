#include "Game/Actor/AI/aiSwitchElectric.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SwitchElectric::SwitchElectric(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool SwitchElectric::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchElectric::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("オフ", nullptr);
}

// NON_MATCHING: the compiler lays the density branches and the shared child-change tail out in
// a different order; the calls, comparison and resulting child changes are identical.
void SwitchElectric::calc_() {
    auto* child = getCurrentChild();
    auto* chemical = getActor()->getChemicalStuff();
    if (child->isChangeable() || child->isFinished() || child->isFailed()) {
        const f32 density = chemical->updateEnergyDensity(*mElecReq_s, *mVolReq_s,
                                                          ksys::VFR::instance()->getDeltaFrame());

        const bool is_on = isCurrentChild("オン");
        if (density >= 1.0f) {
            if (!is_on)
                changeChild("オン", nullptr);
        } else if (!isCurrentChild("オフ")) {
            changeChild("オフ", nullptr);
        }
    }
}

void SwitchElectric::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchElectric::loadParams_() {
    getStaticParam(&mElecReq_s, "ElecReq");
    getStaticParam(&mVolReq_s, "VolReq");
}

}  // namespace uking::ai
