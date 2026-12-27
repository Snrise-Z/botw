#include "Game/Actor/Query/queryIsRideHorse.h"
#include <evfl/Query.h>
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::query {

IsRideHorse::IsRideHorse(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsRideHorse::~IsRideHorse() = default;

// NON_MATCHING: a null ride-info result goes straight to the epilogue instead of setting the
// already-zero return register to zero again.
int IsRideHorse::doQuery() {
    auto* actor = mActor;
    if (actor && actor->getRideInfo())
        return actor->getRideInfo()->mRideState & 1;
    return 0;
}

void IsRideHorse::loadParams(const evfl::QueryArg& arg) {}

void IsRideHorse::loadParams() {}

}  // namespace uking::query
