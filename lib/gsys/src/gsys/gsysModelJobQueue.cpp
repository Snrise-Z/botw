#include "gsys/gsysModelJobQueue.h"

namespace gsys {

ModelJobQueue::Job::~Job() = default;

void ModelJobQueue::Job::invoke() {
    mQueue->invoke_(mType, mPhase, mBeginIndex, mEndIndex);
}

}  // namespace gsys
