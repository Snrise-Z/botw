#include "Game/Actor/AI/aiVacuumedBombDamageSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

VacuumedBombDamageSelect::VacuumedBombDamageSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

VacuumedBombDamageSelect::~VacuumedBombDamageSelect() = default;

bool VacuumedBombDamageSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void VacuumedBombDamageSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mActor->getDamageMgr());
    auto* actor_link = sead::DynamicCast<uking::ActorLink>(
        *static_cast<uking::ActorLink**>(mVacuumedExplodingBomb_a));

    if (damage_mgr && actor_link && damage_mgr->getAttacker()->hasProc() &&
        *damage_mgr->getAttacker() == actor_link->mProcLink) {
        changeChild("体内爆発", params);
    } else {
        changeChild("その他", params);
    }
}

void VacuumedBombDamageSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void VacuumedBombDamageSelect::calc_() {}

bool VacuumedBombDamageSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool VacuumedBombDamageSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void VacuumedBombDamageSelect::loadParams_() {
    getAITreeVariable(&mVacuumedExplodingBomb_a, "VacuumedExplodingBomb");
}

}  // namespace uking::ai
