#include "Game/Actor/Action/actionAdvanceTime.h"

#include "Game/Scene/Resetter.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace uking::action {

AdvanceTime::AdvanceTime(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AdvanceTime::~AdvanceTime() = default;

bool AdvanceTime::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only. The time constants of the switch are loaded from one shared
// constant pool with a per-case offset here (one of the loads is hoisted above the jump table),
// while the original refers to every constant with its own page-relative load; register
// allocation and block layout differ too.
void AdvanceTime::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsResetting = false;

    auto* mgr = ksys::world::Manager::instance();
    auto* time_mgr = mgr ? mgr->getTimeMgr() : nullptr;
    if (!time_mgr) {
        setFailed();
        return;
    }

    ksys::snd::onTimeOfDayChanged();

    if (*mDestTime_d != -1) {
        // DestTime selects one of the fixed times of the day, encoded as a TimeMgr time value
        // (15 units per hour).
        f32 time;
        switch (*mDestTime_d) {
        case 0:
            time = ksys::world::timeToFloat(5, 0);
            break;
        case 1:
            time = ksys::world::timeToFloat(12, 0);
            break;
        case 2:
        case 13:
            time = ksys::world::timeToFloat(21, 0);
            break;
        case 3:
            time = ksys::world::timeToFloat(6, 0);
            break;
        case 4:
            time = ksys::world::timeToFloat(16, 0);
            break;
        case 5:
            time = ksys::world::timeToFloat(20, 0);
            break;
        case 6:
            time = ksys::world::timeToFloat(3, 0);
            break;
        case 7:
            time = ksys::world::timeToFloat(4, 0);
            break;
        case 8:
            time = ksys::world::timeToFloat(7, 0);
            break;
        case 9:
            time = ksys::world::timeToFloat(10, 0);
            break;
        case 10:
            time = ksys::world::timeToFloat(13, 0);
            break;
        case 11:
            time = ksys::world::timeToFloat(17, 0);
            break;
        case 12:
            time = ksys::world::timeToFloat(19, 0);
            break;
        case 14:
            time = ksys::world::timeToFloat(24, 0);
            break;
        default:
            setFailed();
            return;
        }

        time_mgr->setTime(time);
        if (*mDirectTime_d != -1) {
            setFailed();
            return;
        }
        if (*mPassTime_d != -1) {
            setFailed();
            return;
        }
    } else if (*mDirectTime_d != -1) {
        // DirectTime is an hour of the day (0-23).
        time_mgr->setTime(*mDirectTime_d * 15.0f);
        if (*mDestTime_d != -1) {
            setFailed();
            return;
        }
        if (*mPassTime_d != -1) {
            setFailed();
            return;
        }
    }

    if (*mPassTime_d != -1) {
        // PassTime is the number of hours to advance the current time by.
        f32 time = *mPassTime_d * 15.0f + time_mgr->getTime();
        if (time >= 360.0f)
            time -= 360.0f;
        time_mgr->setTime(time);
        if (*mDestTime_d != -1) {
            setFailed();
            return;
        }
        if (*mDirectTime_d != -1) {
            setFailed();
            return;
        }
    }
}

void AdvanceTime::leave_() {
    ksys::act::ai::Action::leave_();
}

void AdvanceTime::loadParams_() {
    getDynamicParam(&mDestTime_d, "DestTime");
    getDynamicParam(&mDirectTime_d, "DirectTime");
    getDynamicParam(&mPassTime_d, "PassTime");
    getDynamicParam(&mActReset_d, "ActReset");
}

// NON_MATCHING: codegen only. The reset option that is passed to Resetter::startReset() as zero is
// moved into the argument register as a full 64-bit zero by the original and as a 32-bit zero
// here; every other instruction matches.
void AdvanceTime::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!*mActReset_d) {
        setFinished();
        return;
    }

    auto* resetter = uking::Resetter::instance();
    if (mIsResetting) {
        if (resetter->finishedReset())
            setFinished();
        return;
    }

    if (resetter->startReset(1, 0, sead::SafeString::cEmptyString, false, false))
        mIsResetting = true;
}

}  // namespace uking::action
