#include "Game/Actor/Action/actionPlayASForTimelineWithSword.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PlayASForTimelineWithSword::PlayASForTimelineWithSword(const InitArg& arg)
    : PlayASForTimeline(arg) {}

void PlayASForTimelineWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForTimeline::enter_(params);
}

void PlayASForTimelineWithSword::leave_() {
    PlayASForTimeline::leave_();

    auto* actor = mActor;
    if (!sead::IsDerivedFrom<uking::act::Player>(actor))
        return;

    if (*mIsHold_d)
        actor->getWeapons()->setSlotActive(0, true);
    else
        actor->getWeapons()->setSlotActive(0, false);
}

void PlayASForTimelineWithSword::loadParams_() {
    PlayASForTimeline::loadParams_();
    getDynamicParam(&mIsHold_d, "IsHold");
}

void PlayASForTimelineWithSword::calc_() {
    PlayASForTimeline::calc_();

    if (mActor->getASList()->invokeSequenceCallback(0x53, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        setIsHold(false);
    if (mActor->getASList()->invokeSequenceCallback(0x54, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        setIsHold(true);
}

}  // namespace uking::action
