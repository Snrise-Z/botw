#include "Game/Actor/AI/aiHorseRideDamagedSelector.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideDamagedSelector::HorseRideDamagedSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRideDamagedSelector::~HorseRideDamagedSelector() = default;

bool HorseRideDamagedSelector::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool HorseRideDamagedSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool HorseRideDamagedSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseRideDamagedSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mActor->getDamageMgr());
    if (damage_mgr && damage_mgr->checkDamageFlags(17))
        changeChild("騎乗", params);
    else
        changeChild("それ以外", params);
}

void HorseRideDamagedSelector::calc_() {}

void HorseRideDamagedSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideDamagedSelector::loadParams_() {}

}  // namespace uking::ai
