#include "Game/Actor/actASEvents.h"

namespace uking::act {

// NON_MATCHING: every field receives the same value as in the original, but the compiler emits the
// member stores in a different order. Codegen only.
ASEvents::ASEvents(ksys::act::Actor* actor)
    : mActor(actor), mNames(mNameStorage), mNumNames(2), _28(0) {}

ASEvents::~ASEvents() = default;

}  // namespace uking::act
