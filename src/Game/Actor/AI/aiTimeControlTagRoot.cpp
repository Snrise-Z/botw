#include "Game/Actor/AI/aiTimeControlTagRoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The original tail-branches to the routine that
// zero-initialises the members after the vtable pointer store; this build calls the routine and
// then returns. The initialised values are identical.
TimeControlTagRoot::TimeControlTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TimeControlTagRoot::~TimeControlTagRoot() = default;

bool TimeControlTagRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TimeControlTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // The actor's "Id" map unit parameter is looked up, but the result is discarded by the
    // original code.
    const char* id;

    if (*mIsDirectTime_m) {
        if (*mStartTime_m == *mEndTime_m)
            mActor->getMapObjIter().tryGetParamStringByKey(&id, "Id");
        const bool any_flag = *mIsMorningA_m | *mIsMorningB_m | *mIsNoonA_m | *mIsNoonB_m |
                              *mIsEveningA_m | *mIsEveningB_m | *mIsNightA_m;
        if (any_flag | *mIsNightB_m)
            mActor->getMapObjIter().tryGetParamStringByKey(&id, "Id");
    } else {
        if (*mStartTime_m != *mEndTime_m)
            mActor->getMapObjIter().tryGetParamStringByKey(&id, "Id");
        const bool any_flag = *mIsMorningA_m | *mIsMorningB_m | *mIsNoonA_m | *mIsNoonB_m |
                              *mIsEveningA_m | *mIsEveningB_m | *mIsNightA_m;
        if (!(any_flag | *mIsNightB_m))
            mActor->getMapObjIter().tryGetParamStringByKey(&id, "Id");
    }

    if (isTimeConditionMet())
        changeChild("On");
    else
        changeChild("Off");
}

void TimeControlTagRoot::calc_() {
    mActor->refreshState();

    if (isTimeConditionMet()) {
        if (isCurrentChild("Off"))
            changeChild("On");
    } else if (isCurrentChild("On")) {
        changeChild("Off");
    }
}

void TimeControlTagRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TimeControlTagRoot::loadParams_() {
    getMapUnitParam(&mStartTime_m, "StartTime");
    getMapUnitParam(&mEndTime_m, "EndTime");
    getMapUnitParam(&mStartTimeMinute_m, "StartTimeMinute");
    getMapUnitParam(&mEndTimeMinute_m, "EndTimeMinute");
    getMapUnitParam(&mIsDirectTime_m, "IsDirectTime");
    getMapUnitParam(&mIsMorningA_m, "IsMorningA");
    getMapUnitParam(&mIsMorningB_m, "IsMorningB");
    getMapUnitParam(&mIsNoonA_m, "IsNoonA");
    getMapUnitParam(&mIsNoonB_m, "IsNoonB");
    getMapUnitParam(&mIsEveningA_m, "IsEveningA");
    getMapUnitParam(&mIsEveningB_m, "IsEveningB");
    getMapUnitParam(&mIsNightA_m, "IsNightA");
    getMapUnitParam(&mIsNightB_m, "IsNightB");
}

bool TimeControlTagRoot::isTimeConditionMet() const {
    auto* time_mgr = ksys::world::Manager::instance()->getTimeMgr();

    if (*mIsDirectTime_m) {
        const s32 start_time = *mStartTime_m;
        const s32 end_time = *mEndTime_m;
        const s32 hour = time_mgr->getHour();

        if (start_time < end_time) {
            if (hour < start_time || hour > end_time)
                return false;
        } else if (hour > end_time && hour < start_time) {
            return false;
        }

        const s32 minute = time_mgr->getMinute();
        const bool end_ok = minute < *mEndTimeMinute_m;
        const s32 start_ok = hour == start_time ? (minute >= *mStartTimeMinute_m) : 1;
        return end_time == hour ? end_ok : start_ok;
    }

    bool met = false;
    if (*mIsMorningA_m)
        met = time_mgr->getTimeDivision() == ksys::world::TimeDivision::Morning_A;
    if (*mIsMorningB_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Morning_B;
    if (*mIsNoonA_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Noon_A;
    if (*mIsNoonB_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Noon_B;
    if (*mIsEveningA_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Evening_A;
    if (*mIsEveningB_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Evening_B;
    if (*mIsNightA_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Night_A;
    if (*mIsNightB_m)
        met |= time_mgr->getTimeDivision() == ksys::world::TimeDivision::Night_B;

    return met;
}

}  // namespace uking::ai
