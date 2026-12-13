#include "Game/Actor/Camera/AI/aiCameraEventReturnSavePoint.h"

#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CameraEventReturnSavePoint::CameraEventReturnSavePoint(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventReturnSavePoint::enterEventImpl_(ksys::act::ai::InlineParamPack* params) {
    auto* camera = uking::act::getCamera(this);
    if (!camera || !uking::act::isCameraSnapshotValidMaybe(&camera->getSnapshotState())) {
        changeChild("エラー", nullptr);
        return;
    }

    const s32 state = camera->getSnapshotState().mState;
    switch (state) {
    case 0: {
        ksys::act::ai::InlineParamPack pack;
        pack.addFloat(*mCount_d, "Count", -1);
        pack.addFloat(0.1f, "Cushion", -1);
        pack.addBool(false, "StartCalcOnly", -1);
        pack.addBool(true, "CollisionInterpolateSkip", -1);
        pack.addInt(*mReviseMode_d, "ReviseModeRunning", -1);
        pack.addInt(*mReviseMode_d, "ReviseModeEnd", -1);
        pack.addFloat(0.0f, "LatShiftRange", -1);
        pack.addFloat(0.0f, "LngShiftRange", -1);
        pack.addInt(-1, "ActorIgnoringCollision", -1);
        changeChild("デフォルト", &pack);
        break;
    }
    case 1: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(mSavePoint, "SavePoint", -1);
        pack.addFloat(*mCount_d, "Count", -1);
        changeChild("会話", &pack);
        break;
    }
    default:
        changeChild("エラー", nullptr);
        break;
    }
}

void CameraEventReturnSavePoint::calcEventImpl_() {
    auto* child = getCurrentChild();
    if (!child || child->isFinished() || child->isFailed())
        setFinished();
}

void CameraEventReturnSavePoint::loadEventParamsImpl_() {
    getStaticParam(&mSavePoint_s, "SavePoint");
    getDynamicParam_2(&mReviseMode_d, "ReviseMode");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCollisionInterpolateSkip_d, "CollisionInterpolateSkip");
}

}  // namespace uking::ai
