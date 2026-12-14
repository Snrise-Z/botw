#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventTalk::CameraEventTalk(const InitArg& arg)
    : CameraEvent(arg), mSoundListenerMode(1), mCtrlMode(CtrlMode::Undecided) {}

u32 CameraEventTalk::getSoundListenerMode() const {
    return 1;
}

f32 CameraEventTalk::getHeightOffset() const {
    return 0.0f;
}

bool CameraEventTalk::isAutoMode() const {
    return false;
}

f32 CameraEventTalk::getCount() const {
    return -1.0f;
}

bool CameraEventTalk::isNoConnect() const {
    return getCount() == 0.0f;
}

void CameraEventTalk::initSavePoint() {}

void CameraEventTalk::initCameraPose() {}

void CameraEventTalk::addAutoParamsMaybe(ksys::act::ai::InlineParamPack* params) {}

void CameraEventTalk::addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) {}

// NON_MATCHING: the compiler orders the flag update and the control-mode assignment differently.
void CameraEventTalk::enterEventImpl_(ksys::act::ai::InlineParamPack* params) {
    const u32 listenerMode = getSoundListenerMode();
    mSoundListenerMode = listenerMode < 2 ? static_cast<u8>(listenerMode) : 1;

    initSavePoint();

    mBaseProcLink.reset();
    mTalkState = 0;
    mLatchCount = 0;
    mLatchFlags.makeAllZero();
    mCtrlMode = CtrlMode::Undecided;
    mTalkFlags.set(TalkFlag::ChangeChildRequested);

    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    camera->getControlBlock().clearLatchedActorTarget();
    if (!camera->getControlBlock().getLinkedActorTarget().hasProc())
        initCameraPose();
}

void CameraEventTalk::updateLinkedActorTarget() {
    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    auto& link = camera->getControlBlock().getLinkedActorTarget();
    if (!link.hasProc() || link == mBaseProcLink)
        return;

    mBaseProcLink = link;
    if (mSoundListenerMode != 0)
        mTalkFlags.set(TalkFlag::ChangeChildRequested);

    if (mTalkFlags.isOn(TalkFlag::ChangeChildRequested)) {
        camera->getControlBlock().latchLinkedActorTarget();
        mLatchFlags.set(LatchFlag::LinkedActorLatched);
        if (mLatchCount != 0xff)
            ++mLatchCount;
    }
}

// NON_MATCHING: the compiler lays out the stack frame, the branch blocks and the instruction
// order differently.
void CameraEventTalk::calcEventImpl_() {
    updateLinkedActorTarget();

    const CtrlMode prevMode = mCtrlMode;
    if (mCtrlMode == CtrlMode::Undecided)
        mCtrlMode = isAutoMode() ? CtrlMode::Auto : CtrlMode::Manual;
    else if (mTalkFlags.isOn(TalkFlag::ChangeChildRequested))
        mCtrlMode = CtrlMode::Auto;

    sead::Vector2f stick = sead::Vector2f::zero;
    uking::act::getCameraStickInput(&stick);

    CtrlMode mode;
    if (stick.x != 0.0f || stick.y != 0.0f) {
        mode = CtrlMode::Manual;
        mCtrlMode = CtrlMode::Manual;
    } else {
        mode = mCtrlMode;
    }

    if (mTalkState == 0) {
        ++mTalkState;
    } else if (mTalkFlags.isOn(TalkFlag::ChangeChildRequested)) {
        if (mTalkState != 0xff)
            ++mTalkState;
    }

    if (mode != prevMode || mTalkFlags.isOn(TalkFlag::ChangeChildRequested)) {
        if (mode == CtrlMode::Manual) {
            ksys::act::ai::InlineParamPack pack;
            pack.addFloat(getHeightOffset(), "HeightOffset", -1);
            pack.addFloat(getCount(), "Count", -1);
            bool noConnect = false;
            if (!getCurrentChild())
                noConnect = isNoConnect();
            pack.addBool(noConnect, "NoConnect", -1);
            addManualParamsMaybe(&pack);
            changeChild("マニュアル", &pack);
        } else if (mode == CtrlMode::Auto) {
            ksys::act::ai::InlineParamPack pack;
            pack.addFloat(getHeightOffset(), "HeightOffset", -1);
            bool noConnect = false;
            if (!getCurrentChild())
                noConnect = isNoConnect();
            pack.addBool(noConnect, "NoConnect", -1);
            addAutoParamsMaybe(&pack);
            changeChild("オート", &pack);
        }
        mTalkFlags.reset(TalkFlag::ChangeChildRequested);
    }

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished())
        setFinished();
    else if (child->isFailed())
        setFailed();
}

bool CameraEventTalk::isFinished() const {
    if (ActionBase::isFinished())
        return true;

    auto* child = getCurrentChild();
    if (!child)
        return false;

    if (child->isFinished())
        return true;

    child->isFailed();
    return false;
}

}  // namespace uking::ai
