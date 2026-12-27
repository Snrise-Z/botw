#include "Game/Actor/Horse/actHorseReins.h"

#include <basis/seadNew.h>
#include <new>

namespace uking::act {

HorseReins::HorseReins(const CreateArg& arg) : Actor(arg) {}

HorseReins::~HorseReins() = default;

HorseReins* HorseReins::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) HorseReins(arg);
}

bool HorseReins::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    return true;
}

void HorseReins::onPreDeleteStart_(PrepareArg& arg) {}

void HorseReins::postCalc() {
    if (mFlags.isOn(HideAfterCalc))
        mActorFlags2.set(ActorFlag2::Invisible);
}

// NON_MATCHING: the operands of the final mask that clears the visibility request are reversed.
void HorseReins::calc() {
    auto* horse = sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
    if (horse)
        setModelOpacity(horse->getModelOpacity());

    if (mFlags.isOnAll(ShowRequested | HideRequested)) {
        mFlags.reset(ShowRequested | HideRequested);
    } else if (!mFlags.isOn(ShowRequested)) {
        if (!mFlags.isOn(HideRequested))
            return;
        mActorFlags2.set(ActorFlag2::Invisible);
        mFlags.reset(HideRequested);
    } else {
        mActorFlags2.reset(ActorFlag2::Invisible);
        mFlags.reset(ShowRequested);
    }
}

ksys::act::Actor* HorseReins::getAttachedActor() {
    return sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
}

bool HorseReins::shouldUnload(u32* out_reason) {
    if (mHorseLink.hasProc())
        return false;
    return shouldUnloadBecauseOfDistance(out_reason);
}

}  // namespace uking::act
