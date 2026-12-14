#include "Game/Actor/AI/aiPreyDeadCauseSelector.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::ai {

PreyDeadCauseSelector::PreyDeadCauseSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PreyDeadCauseSelector::~PreyDeadCauseSelector() = default;

bool PreyDeadCauseSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyDeadCauseSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (!damage_mgr) {
        setFailed();
        return;
    }

    const s32 damage_type = damage_mgr->getDamageType();
    const s32 damage_reaction = damage_mgr->getReactionType();
    if (uking::act::isFallDamageType(damage_type) || damage_reaction == 0xf)
        changeChild("落下");
    else
        changeChild("通常");
}

void PreyDeadCauseSelector::calc_() {}

void PreyDeadCauseSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PreyDeadCauseSelector::loadParams_() {}

}  // namespace uking::ai
