#include "Game/Actor/actActorTimer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking {

void ActorTimer::update() {
    mTimer.previous_value = mTimer.value;

    f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (mActor) {
        if (auto* field = mActor->getField598()) {
            // TODO: Actor::_598 (the "area management" object) is not decompiled yet; +0x40 is
            // its time scale.
            delta += *reinterpret_cast<f32*>(static_cast<u8*>(field) + 0x40);
        }
    }

    mTimer.value += delta * mTimer.rate;
}

}  // namespace uking
