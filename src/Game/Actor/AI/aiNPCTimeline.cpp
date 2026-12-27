#include "Game/Actor/AI/aiNPCTimeline.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actSchedule.h"

namespace uking::ai {

NPCTimeline::NPCTimeline(const InitArg& arg) : TimelineAI(arg) {}

NPCTimeline::~NPCTimeline() = default;

bool NPCTimeline::init_(sead::Heap* heap) {
    return TimelineAI::init_(heap);
}

void NPCTimeline::enter_(ksys::act::ai::InlineParamPack* params) {
    TimelineAI::enter_(params);
}

void NPCTimeline::calc_() {
    TimelineAI::calc_();
    auto* schedule = mActor->getSchedule();
    if (!schedule || !schedule->mRestartTimeline)
        return;

    if (!schedule->mTimelineName.isEmpty()) {
        ksys::act::ai::InlineParamPack pack;
        addTimelineParams(schedule->mTimelineName, &pack);
        changeChild(schedule->mTimelineName.cstr(), &pack);
    }
    schedule->mRestartTimeline = false;
}

void NPCTimeline::addTimelineParams(const sead::SafeString& name,
                                    ksys::act::ai::InlineParamPack* params) const {
    if (!name.startsWith("Wander"))
        return;

    const auto* child = getCurrentChild();
    bool reset_path = child && sead::SafeString(child->getName()) != name;
    const auto* schedule = mActor->getSchedule();
    if (schedule && !schedule->mIsInitialNode)
        reset_path = true;
    if (params)
        params->addBool(reset_path, "IsPathRest", -1);
}

void NPCTimeline::leave_() {
    TimelineAI::leave_();
}

void NPCTimeline::loadParams_() {
    TimelineAI::loadParams_();
}

}  // namespace uking::ai
