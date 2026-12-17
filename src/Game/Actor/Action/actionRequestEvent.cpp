#include "Game/Actor/Action/actionRequestEvent.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::action {

RequestEvent::RequestEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RequestEvent::~RequestEvent() = default;

bool RequestEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RequestEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* event_mgr = ksys::evt::Manager::instance();
    if (!event_mgr) {
        setFailed();
        return;
    }

    ksys::evt::CallArg arg;
    arg.mUserData = nullptr;

    ksys::evt::Metadata metadata;
    initEvent(&metadata);

    arg.mActor = mActor;
    arg.mMetadata = &metadata;
    arg.mIsAsync = *mIsPauseOtherActors_s;
    event_mgr->callEvent(&arg);

    if (!*mIsWaitRun_s)
        setFinished();
}

void RequestEvent::leave_() {
    ksys::act::ai::Action::leave_();
}

void RequestEvent::loadParams_() {
    getStaticParam(&mIsSelfEvent_s, "IsSelfEvent");
    getStaticParam(&mIsAddEntrySelfName_s, "IsAddEntrySelfName");
    getStaticParam(&mIsLoadEvent_s, "IsLoadEvent");
    getStaticParam(&mIsPauseOtherActors_s, "IsPauseOtherActors");
    getStaticParam(&mIsWaitRun_s, "IsWaitRun");
    getStaticParam(&mEventName_s, "EventName");
    getStaticParam(&mEntryPointName_s, "EntryPointName");
}

void RequestEvent::initEvent(ksys::evt::Metadata* metadata) {
    sead::SafeString event_name = mEventName_s;
    sead::FixedSafeString<128> entry_point_name(mEntryPointName_s);

    if (*mIsSelfEvent_s) {
        auto* schedule = mActor->getSchedule();
        if (schedule && !schedule->mSelfEventName.isEmpty()) {
            event_name = schedule->mSelfEventName;
            entry_point_name.appendWithFormat("_%s", mActor->getName().cstr());
        } else {
            event_name = mActor->getName();
        }
    }

    metadata->init(event_name.cstr(), entry_point_name.cstr(), "");
}

void RequestEvent::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
