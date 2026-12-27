#include "Game/Actor/actActorFrameCounter.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/System/VFR.h"

namespace uking {

void ActorFrameCounter::update(f32 rate) {
    f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (mActor) {
        if (auto* lod_state = mActor->getLodState())
            delta += lod_state->getTimeScale();
    }

    mValue += delta * rate;
}

}  // namespace uking
