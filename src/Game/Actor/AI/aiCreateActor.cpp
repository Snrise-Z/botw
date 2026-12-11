#include "Game/Actor/AI/aiCreateActor.h"

namespace uking::ai {

CreateActor::CreateActor(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CreateActor::~CreateActor() = default;

bool CreateActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CreateActor::enter_(ksys::act::ai::InlineParamPack* params) {
    requestCreateActorAndChangeChild();
}

void CreateActor::leave_() {
    if (mProcHandle.isAllocatedOrFailed())
        mProcHandle.deleteProc();
}

void CreateActor::loadParams_() {
    getStaticParam(&mCreatePriorityState_s, "CreatePriorityState");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorName_s, "ActorName");
}

}  // namespace uking::ai
