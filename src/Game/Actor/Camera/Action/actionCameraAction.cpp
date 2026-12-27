#include "Game/Actor/Camera/Action/actionCameraAction.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

namespace {
constexpr u8 cMoveBackPlaying = 1;

void fadeSound(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(-1);
}
}  // namespace

CameraAction::CameraAction(const InitArg& arg)
    : ksys::act::ai::Action(arg), uking::act::CameraAccessor(this) {}

bool CameraAction::init_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return initImpl_(heap);
}

void CameraAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CameraAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void CameraAction::loadParams_() {
    getStaticParam(&mBowFlag_s, "BowFlag");
    loadParamsImpl_();
}

void CameraAction::calc_() {
    ksys::act::ai::Action::calc_();
}

bool CameraAction::initImpl_(sead::Heap*) {
    return true;
}

void CameraAction::enterImpl_(ksys::act::ai::InlineParamPack*) {}

void CameraAction::calcImpl_() {}

void CameraAction::leaveImpl_() {}

void CameraAction::loadParamsImpl_() {}

s32 CameraAction::getSoundListenerMode() const {
    return 0;
}

bool CameraAction::shouldSetCameraFlag4000() const {
    return true;
}

void CameraAction::updateCameraUpVector() {
    if (auto* camera = act::getCamera(this))
        act::updateCameraUpFromTwist(&camera->getControlBlock().getState());
}

void CameraAction::updateFramesSinceEvent() {
    if (auto* camera = act::getCamera(this)) {
        auto& frames = camera->getSnapshotState().mFramesSinceEvent;
        if (frames != 0xff)
            ++frames;
    }
}

void CameraAction::fadeMoveBackSLink() {
    if (mSoundFlags & cMoveBackPlaying) {
        mSoundFlags &= ~cMoveBackPlaying;
        fadeSound(mMoveBackSound);
    }
}

// NON_MATCHING: this build keeps the handle address in an extra saved register throughout the
// fade and property calls instead of forming it just before emission.
void CameraAction::emitMoveBackSLink(f32 direction_dot) {
    if (mSoundFlags & cMoveBackPlaying)
        fadeSound(mMoveBackSound);
    getActor()->setXLinkPropertyValue(0x19, direction_dot, false);
    mSoundFlags |= cMoveBackPlaying;
    ksys::snd::emitSLink(getActor(), "MoveBack", &mMoveBackSound);
}

}  // namespace uking::action
