#include "Game/Actor/AI/aiTargetActorGrabAdapter.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

TargetActorGrabAdapter::TargetActorGrabAdapter(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetActorGrabAdapter::~TargetActorGrabAdapter() = default;

bool TargetActorGrabAdapter::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetActorGrabAdapter::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool TargetActorGrabAdapter::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler coalesces two adjacent component stores of the translated position
// into a single pair store and schedules the string setup slightly differently. The logic is
// identical.
void TargetActorGrabAdapter::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    // 0x08000001: sent to the target actor to notify it that it is being grabbed.
    sendMessageMaybe(*accessor.getMessageTransceiverId(), 0x08000001, mActor);

    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    pack.addVec3(target_pos, "TargetPos", -1);

    changeChild("行動", &pack);
}

// NON_MATCHING: the compiler coalesces two adjacent component stores of the position into a
// single pair store. The logic is identical.
void TargetActorGrabAdapter::calc_() {
    auto* child = getCurrentChild();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
    child->setDynamicParam(target_pos, "TargetPos");
    child->setDynamicParam(*mTargetActor_d, "TargetActor");
}

void TargetActorGrabAdapter::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetActorGrabAdapter::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
