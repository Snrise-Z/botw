#include "Game/Actor/AI/behaviorEmitGanonHalfLifeDamageSe.h"

#include "Game/Actor/actLastBoss.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

EmitGanonHalfLifeDamageSe::EmitGanonHalfLifeDamageSe(const InitArg& arg) : Behavior(arg) {}

EmitGanonHalfLifeDamageSe::~EmitGanonHalfLifeDamageSe() = default;

bool EmitGanonHalfLifeDamageSe::init_(sead::Heap* heap) {
    return true;
}

void EmitGanonHalfLifeDamageSe::enter() {
    mWasAtHalfLife = static_cast<uking::act::LastBoss*>(mActor)->isLifeAtOrBelowMaxRatio(0.5f);
}

void EmitGanonHalfLifeDamageSe::calc() {
    const bool at_half_life =
        static_cast<uking::act::LastBoss*>(mActor)->isLifeAtOrBelowMaxRatio(0.5f);
    if (!mWasAtHalfLife && at_half_life)
        ksys::xlink::xlinkSearchAndEmit(mActor, "DamageHalfLife", ksys::xlink::SearchType::Both,
                                        nullptr);
    mWasAtHalfLife = at_half_life;
}

void EmitGanonHalfLifeDamageSe::leave() {}

void EmitGanonHalfLifeDamageSe::loadParams() {}

}  // namespace uking::behavior
