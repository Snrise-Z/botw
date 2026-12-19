#include "Game/Actor/AI/aiKakarikoKokkoTimeline.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/actVillagerMgr.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::ai {

KakarikoKokkoTimeline::KakarikoKokkoTimeline(const InitArg& arg) : AnimalTimelineAI(arg) {}

KakarikoKokkoTimeline::~KakarikoKokkoTimeline() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool KakarikoKokkoTimeline::init_(sead::Heap* heap) {
    if (!AnimalTimelineAI::init_(heap))
        return false;

    auto* schedule = mActor->getSchedule();
    if (!schedule)
        return false;

    schedule->mFlags.setBit(1);
    updateTimelineName();
    return true;
}

void KakarikoKokkoTimeline::updateTimelineName() {
    auto* schedule = mActor->getSchedule();
    if (!schedule)
        return;

    if (!mCheckGatheredFlagName_m.isEmpty() &&
        (mEndForceChangeFlagName_s.isEmpty() ||
         !ksys::gdt::getBoolByKey(mEndForceChangeFlagName_s, false)) &&
        !mStartForceChangeFlagName_s.isEmpty() &&
        ksys::gdt::getBoolByKey(mStartForceChangeFlagName_s, false) &&
        ksys::gdt::getBoolByKey(mCheckGatheredFlagName_m, false)) {
        mTimelineName = mForceChangeChildKeyName_s;
        schedule->mCurrentNodeName = mTimelineName;
        return;
    }

    mTimelineName = TimelineAI::getTimelineName();
    schedule->mCurrentNodeName = sead::SafeString("");
}

void KakarikoKokkoTimeline::enter_(ksys::act::ai::InlineParamPack* params) {
    updateTimelineName();

    ksys::act::Actor* actor = mActor;
    if (!actor->getSpecialJobTypesMaskOverride().isOnBit(int(ksys::act::JobType::PreCalc))) {
        auto* placement_mgr = ksys::map::PlacementMgr::instance();
        if (placement_mgr && placement_mgr->mVillagerMgr)
            placement_mgr->mVillagerMgr->updateVillagerPositionMaybe(actor, true);
    }

    AnimalTimelineAI::enter_(params);
}

void KakarikoKokkoTimeline::calc_() {
    updateTimelineName();
    AnimalTimelineAI::calc_();
}

void KakarikoKokkoTimeline::leave_() {
    AnimalTimelineAI::leave_();
}

void KakarikoKokkoTimeline::loadParams_() {
    AnimalTimelineAI::loadParams_();
    getStaticParam(&mForceChangeChildKeyName_s, "ForceChangeChildKeyName");
    getStaticParam(&mStartForceChangeFlagName_s, "StartForceChangeFlagName");
    getStaticParam(&mEndForceChangeFlagName_s, "EndForceChangeFlagName");
    getMapUnitParam(&mCheckGatheredFlagName_m, "CheckGatheredFlagName");
}

const sead::SafeString& KakarikoKokkoTimeline::getTimelineName() const {
    return mTimelineName;
}

}  // namespace uking::ai
