#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"

namespace ksys::act {

AwarenessSensor::~AwarenessSensor() {
    if (mSourcePool.isBufferReady())
        mSourcePool.freeBuffer();
    mPendingSources.freeBuffer();
}

}  // namespace ksys::act
