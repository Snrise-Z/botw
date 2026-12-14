#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"

namespace ksys::act {

AwarenessFilter::~AwarenessFilter() {
    if (mOwner)
        mOwner->removeFilter(this);
}

}  // namespace ksys::act
