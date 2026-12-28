#include "Game/Actor/Action/actionDungeonMoveAlwaysVibrateCam.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DungeonMoveAlwaysVibrateCam::DungeonMoveAlwaysVibrateCam(const InitArg& arg) : DungeonMove(arg) {}

DungeonMoveAlwaysVibrateCam::~DungeonMoveAlwaysVibrateCam() = default;

bool DungeonMoveAlwaysVibrateCam::init_(sead::Heap* heap) {
    return DungeonMove::init_(heap);
}

void DungeonMoveAlwaysVibrateCam::enter_(ksys::act::ai::InlineParamPack* params) {
    DungeonMove::enter_(params);
}

void DungeonMoveAlwaysVibrateCam::leave_() {
    // Normal arrival already plays the stop effect in DungeonMove::calc_.
    if (!isFinished()) {
        auto* actor = mActor;
        auto* proxy = findSoundProxyObject();
        if (!*mIsSilentOnSuccess_s || !actor->checkGimmickSuccessSignal()) {
            uking::ai::playDungeonStopSoundAndVibration(actor, *mCameraPattern_m, false, proxy,
                                                        *mCameraPower_m, *mCameraRange_m);
        }
    }

    DungeonMove::leave_();
}

void DungeonMoveAlwaysVibrateCam::loadParams_() {
    DungeonMove::loadParams_();
    getStaticParam(&mIsSilentOnSuccess_s, "IsSilentOnSuccess");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

void DungeonMoveAlwaysVibrateCam::calc_() {
    DungeonMove::calc_();
}

}  // namespace uking::action
