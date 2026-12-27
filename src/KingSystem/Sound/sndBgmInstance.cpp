#include "KingSystem/Sound/sndBgmMgr.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

void BgmMgr::BgmInstance::bind(BgmSLinkUser* owner, xlink2::HandleSLink& handle) {
    mOwner = owner;
    mHandle.setCreateId(handle.getCreateId());
    mHandle.setResource(handle.getResource());
    mVolume = 1.0f;
    mPan = 0.0f;
    mTrackVolumes.fill(1.0f);
    mFlags.makeAllZero();
}

void BgmMgr::BgmInstance::reset() {
    mOwner = nullptr;
    mHandle.reset();
}

void BgmMgr::BgmInstance::setTrackVolume(s32 track, f32 volume) {
    if (track >= 0 && track < mTrackVolumes.size())
        mTrackVolumes[track] = volume;
}

namespace {

// HandleSLink::fade is not exposed by the local xlink2 headers.
void fadeHandle(xlink2::HandleSLink& handle, s32 frames) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(frames);
}

}  // namespace

void BgmMgr::BgmInstance::stop(f32 fade_sec) {
    if (fade_sec < 0.0f) {
        fadeHandle(mHandle, -1);
    } else {
        const f32 frames = fade_sec / getSoundFrameDelta();
        fadeHandle(mHandle, s32(frames + (frames >= 0.0f ? 0.5f : -0.5f)));
    }
}

bool BgmMgr::BgmInstance::isValidFor(const BgmSLinkUser* owner) {
    if (mOwner != owner)
        return false;
    auto* event = mHandle.getEvent();
    return event && event->getCreateId() == u32(mHandle.getCreateId());
}

}  // namespace ksys::snd
