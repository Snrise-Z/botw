#include "Game/Actor/Camera/AI/aiCameraEventTalkAIRet.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventTalkAIRet::CameraEventTalkAIRet(const InitArg& arg) : CameraEventTalk(arg) {}

void CameraEventTalkAIRet::loadEventParamsImpl_() {
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam_2(&mSavePoint_d, "SavePoint");
    getDynamicParam_2(&mCount_d, "Count");
}

f32 CameraEventTalkAIRet::getHeightOffset() const {
    return *mHeightOffset_s;
}

f32 CameraEventTalkAIRet::getCount() const {
    if (mTalkState != 1)
        return -1.0f;
    return *mCount_d;
}

void CameraEventTalkAIRet::initSavePoint() {
    mSavePointIdx = *mSavePoint_d;
    if (!uking::act::isValidCameraSavePointIdxMaybe(mSavePointIdx))
        mSavePointIdx = 0;
}

void CameraEventTalkAIRet::initCameraPose() {
    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    camera->getControlBlock().getPose() = camera->getSnapshotState().mPose;
}

void CameraEventTalkAIRet::addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) {
    params->addBool(mTalkState == 1, "Return", -1);
}

}  // namespace uking::ai
