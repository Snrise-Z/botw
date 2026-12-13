#include "Game/Actor/actActorTimer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/System/VFR.h"

namespace uking {

void ActorTimer::update() {
    mTimer.previous_value = mTimer.value;

    f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (mActor) {
        if (auto* lod_state = mActor->getLodState())
            delta += lod_state->getTimeScale();
    }

    mTimer.value += delta * mTimer.rate;
}

}  // namespace uking
