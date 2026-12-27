#include "Game/Actor/AI/aiTargetDynamicActorPos.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

TargetDynamicActorPos::TargetDynamicActorPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetDynamicActorPos::~TargetDynamicActorPos() = default;

bool TargetDynamicActorPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetDynamicActorPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetDynamicActorPos::leave_() {
    TargetActorPos::leave_();
}

void TargetDynamicActorPos::loadParams_() {
    TargetActorPos::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void TargetDynamicActorPos::getTargetPos(sead::Vector3f* pos) const {
    if (mTargetActor_d->hasProc()) {
        ksys::act::ActorLinkConstDataAccess target;
        ksys::act::acquireActor(mTargetActor_d, &target);
        target.getActorMtx().getTranslation(*pos);
    } else {
        pos->set(sead::Vector3f::zero);
    }
}

}  // namespace uking::ai
