#include "Game/Actor/AI/aiTimelineAI.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actSchedule.h"

namespace uking::ai {

TimelineAI::TimelineAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool TimelineAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

const sead::SafeString& TimelineAI::getTimelineName() const {
    auto* schedule = mActor->getSchedule();
    if (!schedule)
        return sead::SafeString::cEmptyString;
    return schedule->mTimelineName;
}

bool TimelineAI::canPlayTimeline(const sead::SafeString& name) const {
    return true;
}

void TimelineAI::addTimelineParams(const sead::SafeString& name,
                                   ksys::act::ai::InlineParamPack* params) const {}

// NON_MATCHING: the logic is identical, but the compiler assigns the stack slots of the local
// SafeString and the InlineParamPack in the opposite order, so every frame-relative access differs.
void TimelineAI::enter_(ksys::act::ai::InlineParamPack* params) {
    // The original reads the actor name through cstr() here; both results are unused.
    const sead::SafeString& actor_name = mActor->getName();
    actor_name.cstr();
    actor_name.cstr();

    const sead::SafeString& timeline_name = getTimelineName();
    if (!timeline_name.isEmpty() && canPlayTimeline(timeline_name)) {
        sead::SafeString name(timeline_name.cstr());
        ksys::act::ai::InlineParamPack pack;
        addTimelineParams(name, &pack);
        changeChild(name.cstr(), &pack);
    } else {
        sead::SafeString name("Idle");
        ksys::act::ai::InlineParamPack pack;
        addTimelineParams(name, &pack);
        changeChild(name.cstr(), &pack);
    }
}

// NON_MATCHING: the logic is identical, but the compiler assigns the stack slots of the local
// SafeString and the InlineParamPack in the opposite order, so every frame-relative access differs.
void TimelineAI::calc_() {
    const sead::SafeString& timeline_name = getTimelineName();
    if (timeline_name.isEmpty())
        return;

    getCurrentChild();
    if (isCurrentChild(timeline_name))
        return;
    if (!canPlayTimeline(timeline_name))
        return;

    {
        sead::SafeString name(timeline_name.cstr());
        ksys::act::ai::InlineParamPack pack;
        addTimelineParams(name, &pack);
        changeChild(name.cstr(), &pack);
    }

    if (!getCurrentChild() || getCurrentChild()->isFailed()) {
        sead::SafeString idle_name("Idle");
        ksys::act::ai::InlineParamPack pack;
        addTimelineParams(idle_name, &pack);
        changeChild(idle_name.cstr(), &pack);
    }
}

void TimelineAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TimelineAI::loadParams_() {
    getStaticParam(&mIntervalToCheckSchedule_s, "IntervalToCheckSchedule");
}

}  // namespace uking::ai
