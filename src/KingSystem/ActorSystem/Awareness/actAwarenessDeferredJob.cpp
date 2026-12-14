#include "KingSystem/ActorSystem/Awareness/actAwarenessDeferredJob.h"

namespace ksys::act {

AwarenessDeferredJob::~AwarenessDeferredJob() {
    // The assignment is a no-op; it keeps the destructor non-trivial so that the compiler emits
    // the vtable pointer update the original destructor performs. The job has nothing to destroy.
    mNext = mNext;
}

}  // namespace ksys::act
