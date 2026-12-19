#include "Game/Actor/AI/aiDamageTypeSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

DamageTypeSelect::DamageTypeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DamageTypeSelect::~DamageTypeSelect() = default;

bool DamageTypeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DamageTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    // The AI's "DamageType" parameter is compared against the damage manager's reaction type.
    auto* damage_mgr = getActor()->getDamageMgr();
    if (damage_mgr && damage_mgr->getReactionType() == *mDamageType_s)
        changeChild("該当", params);
    else
        changeChild("非該当", params);
}

void DamageTypeSelect::calc_() {}

bool DamageTypeSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool DamageTypeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void DamageTypeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DamageTypeSelect::loadParams_() {
    getStaticParam(&mDamageType_s, "DamageType");
}

}  // namespace uking::ai
