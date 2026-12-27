#include "Game/Actor/Camera/actEditCamera.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include "KingSystem/ActorSystem/actBaseProcJob.h"

namespace uking::act {

EditCamera* EditCamera::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) EditCamera(arg);
}

EditCamera::~EditCamera() = default;

EditCamera::InitResult EditCamera::init_() {
    mJobPriority = 5;
    return InitResult::Ok;
}

void EditCamera::onJobPush2_(ksys::act::JobType type) {
    if (type == ksys::act::JobType::Calc1)
        refreshState();
}

int EditCamera::getCalcTiming() {
    return 1;
}

}  // namespace uking::act
