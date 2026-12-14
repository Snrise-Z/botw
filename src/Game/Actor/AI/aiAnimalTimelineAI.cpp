#include "Game/Actor/AI/aiAnimalTimelineAI.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AnimalTimelineAI::AnimalTimelineAI(const InitArg& arg) : TimelineAI(arg) {}

AnimalTimelineAI::~AnimalTimelineAI() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool AnimalTimelineAI::init_(sead::Heap* heap) {
    if (!TimelineAI::init_(heap))
        return false;

    mRailName.clear();
    mActor->setFlag(ksys::act::Actor::ActorFlag::UsesAnimalTimeline, true);
    return true;
}

void AnimalTimelineAI::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mRailName.isEmpty()) {
        TimelineAI::enter_(params);
        return;
    }

    const sead::SafeString& name = getTimelineName();
    ksys::act::ai::InlineParamPack pack;
    addTimelineParams(name, &pack);
    changeChild(name.cstr(), &pack);
}

void AnimalTimelineAI::calc_() {
    TimelineAI::calc_();
}

void AnimalTimelineAI::leave_() {
    TimelineAI::leave_();
}

void AnimalTimelineAI::loadParams_() {
    TimelineAI::loadParams_();
    getAITreeVariable(&mDomesticAnimalRailName_a, "DomesticAnimalRailName");
}

void AnimalTimelineAI::addTimelineParams(const sead::SafeString& name,
                                         ksys::act::ai::InlineParamPack* params) const {
    mRailName.copy(name);
    // The AI tree stores a buffered string even though the variable is typed as a SafeString.
    static_cast<sead::BufferedSafeString*>(mDomesticAnimalRailName_a)->copy(name);
}

}  // namespace uking::ai
