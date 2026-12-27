#include "KingSystem/Sound/Actor/Action/actionEnvSeEmitPointInsectPlayAction.h"

#include <random/seadGlobalRandom.h>
#include <time/seadTickSpan.h>

#include "KingSystem/Sound/sndEnvSeEmitPoint.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace ksys::snd {

namespace {

bool isHandleValid(xlink2::HandleSLink* handle) {
    xlink2::Event* event = handle->getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle->getCreateId());
}

/// Fades or kills the event held by `handle`, mirroring xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 time) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));

    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));

    handle->getEvent()->fade(time);
}

}  // namespace

EnvSeEmitPointInsectPlayAction::EnvSeEmitPointInsectPlayAction(const InitArg& arg)
    : ksys::act::ai::Action(arg), mHour(-1), mFadeTime(-1.0f) {
    mMode = 0;
    mHandle = nullptr;
    mTick = nn::os::GetSystemTick();
    mPlaying = false;
}

EnvSeEmitPointInsectPlayAction::~EnvSeEmitPointInsectPlayAction() {
    if (mHandle != nullptr) {
        fadeHandle(mHandle, -1);
        delete mHandle;
        mHandle = nullptr;
    }
}

bool EnvSeEmitPointInsectPlayAction::init_(sead::Heap* heap) {
    mHandle = new (heap) xlink2::HandleSLink;
    return true;
}

void EnvSeEmitPointInsectPlayAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mHour = -1;
    mFadeTime = -1.0f;
    mMode = 0;
    mTick = nn::os::GetSystemTick();
    mPlaying = false;
}

void EnvSeEmitPointInsectPlayAction::leave_() {
    if (mHandle != nullptr)
        fadeHandle(mHandle, -1);
}

void EnvSeEmitPointInsectPlayAction::loadParams_() {}

// NON_MATCHING: equivalent logic; the original selects the day/night mode with branches
// instead of a conditional increment, materialises the hour/fade-time pair with a single
// paired store in one place and two stores in another, and allocates registers differently.
void EnvSeEmitPointInsectPlayAction::calc_() {
    if (mHandle == nullptr)
        return;

    world::TimeMgr* time_mgr = world::Manager::instance()->getTimeMgr();
    f32 time = time_mgr->getTime();
    s32 hour = time_mgr->getHour();

    if (EnvSePointMgr* mgr = SoundMgr::instance()->mEnvSePointMgr) {
        const f32 override_time = mgr->mTimeOverride;
        if (override_time >= 0.0f) {
            mHour = 0;
            mFadeTime = -1.0f;
            if (override_time < 75.0f || override_time >= 255.0f)
                mMode = 2;
            else
                mMode = 1;
            hour = 0;
            time = override_time;
        }
    }

    if (hour != mHour) {
        if (time < 75.0f || time >= 255.0f) {
            if (mMode != 2) {
                f32 duration = 300.0f - time;
                if (time > 300.0f || time < 255.0f)
                    duration = 0.0f;
                mFadeTime = time + duration * sead::GlobalRandom::instance()->getF32();
            }
            mMode = 2;
        } else {
            if (mMode != 1) {
                f32 duration = 120.0f - time;
                if (duration < 0.0f)
                    duration = 0.0f;
                else if (duration > 45.0f)
                    duration = 45.0f;
                mFadeTime = time + duration * sead::GlobalRandom::instance()->getF32();
            }
            mMode = 1;
        }
    }
    mHour = hour;

    bool should_stop = false;
    if (mFadeTime >= 0.0f && time >= mFadeTime) {
        if (isHandleValid(mHandle))
            fadeHandle(mHandle, 0x78);
        mFadeTime = -1.0f;
        should_stop = true;
    } else {
        bool can_play = false;
        if (mMode != 0) {
            EnvSeEmitPoint* point = sead::DynamicCast<EnvSeEmitPoint>(mActor);
            const bool point_ready = point != nullptr && point->mIsInitialized;
            EnvSePointMgr* mgr = SoundMgr::instance()->mEnvSePointMgr;
            if ((mgr == nullptr ||
                 (!mgr->mOutdoorLifeDucked && mgr->mWeatherFade.getValue() > 0.51f)) &&
                point_ready && !point->mIsCulled)
                can_play = true;
        }

        if (can_play) {
            if (isHandleValid(mHandle)) {
                should_stop = true;
            } else if (!mPlaying) {
                const f32 ms = sead::GlobalRandom::instance()->getF32Range(0.0f, 4.0f) * 1000.0f;
                mTick = nn::os::Tick(nn::os::GetSystemTick().GetInt64Value() +
                                     sead::TickSpan::makeFromMilliSeconds(s64(ms)).toS64());
                mPlaying = true;
            } else if (nn::os::GetSystemTick().GetInt64Value() > mTick.GetInt64Value()) {
                const char* name = mMode == 1 ? "InsectDay" : "InsectNight";
                *mHandle = searchAndEmitSLink(mActor, name, false);
                if (isHandleValid(mHandle))
                    // xlink2::Event::getBitFlag() only exposes a const reference.
                    const_cast<sead::BitFlag32&>(mHandle->getEvent()->getBitFlag()).resetBit(1);
                should_stop = true;
            }
        } else {
            if (isHandleValid(mHandle))
                fadeHandle(mHandle, 0x2d);
            should_stop = true;
        }
    }

    if (should_stop) {
        mPlaying = false;
        mTick = nn::os::GetSystemTick();
    }

    if (EnvSeEmitPoint* point = sead::DynamicCast<EnvSeEmitPoint>(mActor))
        point->mHasSound = isHandleValid(mHandle);
}

}  // namespace ksys::snd
