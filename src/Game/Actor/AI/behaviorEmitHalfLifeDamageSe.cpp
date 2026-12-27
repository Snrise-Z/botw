#include "Game/Actor/AI/behaviorEmitHalfLifeDamageSe.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

EmitHalfLifeDamageSe::EmitHalfLifeDamageSe(const InitArg& arg) : Behavior(arg) {}

EmitHalfLifeDamageSe::~EmitHalfLifeDamageSe() = default;

bool EmitHalfLifeDamageSe::init_(sead::Heap* heap) {
    return true;
}

void EmitHalfLifeDamageSe::enter() {
    mWasAtHalfLife = uking::act::checkHpRate(mActor, 0.5f);
}

void EmitHalfLifeDamageSe::calc() {
    const bool at_half_life = uking::act::checkHpRate(mActor, 0.5f);
    if (!mWasAtHalfLife && at_half_life)
        ksys::xlink::xlinkSearchAndEmit(mActor, "DamageHalfLife", ksys::xlink::SearchType::Both,
                                        nullptr);
    mWasAtHalfLife = at_half_life;
}

void EmitHalfLifeDamageSe::leave() {}

void EmitHalfLifeDamageSe::loadParams() {}

}  // namespace uking::behavior
