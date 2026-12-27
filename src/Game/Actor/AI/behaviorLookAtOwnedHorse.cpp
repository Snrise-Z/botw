#include "Game/Actor/AI/behaviorLookAtOwnedHorse.h"

#include "Game/Actor/NPC/actNpc.h"

namespace uking::behavior {

LookAtOwnedHorse::LookAtOwnedHorse(const InitArg& arg) : InterestNeckControl(arg) {}

LookAtOwnedHorse::~LookAtOwnedHorse() = default;

bool LookAtOwnedHorse::init_(sead::Heap* heap) {
    if (!InterestNeckControl::init_(heap))
        return false;
    mNpc = sead::DynamicCast<uking::act::NPC>(mActor);
    return true;
}

void LookAtOwnedHorse::enter() {
    InterestNeckControl::enter();
}

void LookAtOwnedHorse::leave() {
    InterestNeckControl::leave();
}

void LookAtOwnedHorse::loadParams() {
    InterestNeckControl::loadParams();
    getF32(&mDistance, "Distance");
}

}  // namespace uking::behavior
