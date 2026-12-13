#include "KingSystem/Resource/resMemoryTask.h"
#include "KingSystem/Resource/resSystem.h"

namespace ksys::res {

MemoryTask::MemoryTask(sead::Heap* heap) : ManagedTask(heap) {}

void MemoryTask::onRun_() {}

void MemoryTask::prepareImpl_(TaskRequest* req_) {
    auto* req = static_cast<MemoryTaskRequest*>(req_);
    mData.mDeleteImmediately = req->mDeleteImmediately;
    mData.mCount = req->mCount;
    mData.mHeapName = req->mHeapName;
    setUserData();
}

void MemoryTask::preRemoveImpl_() {
    if (returnFalse())
        stubbedLogFunction();
}

}  // namespace ksys::res
