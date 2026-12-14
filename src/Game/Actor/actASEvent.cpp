#include "Game/Actor/actASEvent.h"

namespace uking::act {

// NON_MATCHING: the compiler schedules the stores in a different order (it does not combine the two
// names-buffer fields into one store), but every value stored is identical. Codegen only.
ASEvents::ASEvents(ksys::act::Actor* actor)
    : mActor(actor), mNames(mNameStorage), mNumNames(2), _28(0) {}

ASEvents::~ASEvents() = default;

}  // namespace uking::act
