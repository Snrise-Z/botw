#include "KingSystem/ActorSystem/Awareness/actAwarenessMiscUtils.h"
#include <utility/aglParameter.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"

namespace ksys::act {

u32 calcAwarenessHash(const sead::SafeString& key) {
    return agl::utl::ParameterBase::calcHash(key);
}

void Awareness::DeferredJobQueue::finalize() {
    while (mJobHead) {
        AwarenessDeferredJob* job = mJobHead;
        mJobHead = job->mNext;
        job->mNext = nullptr;
    }
    mJobTail = nullptr;
}

}  // namespace ksys::act
