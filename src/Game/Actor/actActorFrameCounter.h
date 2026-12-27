#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// A frame counter with the rate supplied by the caller on each update.
class ActorFrameCounter {
public:
    explicit ActorFrameCounter(ksys::act::Actor* actor) : mActor(actor) {}

    void update(f32 rate);
    void reset(f32 value) { mValue = value; }
    f32 getValue() const { return mValue; }

private:
    ksys::act::Actor* mActor;
    f32 mValue = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ActorFrameCounter, 0x10);

}  // namespace uking
