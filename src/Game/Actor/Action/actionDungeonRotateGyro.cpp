#include "Game/Actor/Action/actionDungeonRotateGyro.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Framework/frmSystem.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"

namespace uking::action {

DungeonRotateGyro::DungeonRotateGyro(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DungeonRotateGyro::~DungeonRotateGyro() {
    if (mRotateHandle) {
        delete mRotateHandle;
        mRotateHandle = nullptr;
    }
}

bool DungeonRotateGyro::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DungeonRotateGyro::enter_(ksys::act::ai::InlineParamPack*) {
    mFieldBodyGroup = mActor->getFieldBodyGroup();
    mTransformIndex = *mInitDgnPriority_m;
    sead::Matrix34f home;
    mActor->getHomeMtx(&home);
    sead::Matrix33CalcCommon<f32>::copy(mRotation, home);

    {
        ksys::act::ActorLinkConstDataAccess player;
        act::PlayerInfo::getPlayerMaybe(&player);
        sead::Vector3f forward;
        player.getActorMtx().getBase(forward, 2);
        forward.y = 0.0f;
        forward.normalize();
        const auto up = sead::Vector3f::ey;
        auto right = up.cross(forward);
        right.normalize();
        mPlayerYawMtx.setBase(0, right);
        mPlayerYawMtx.setBase(1, up);
        mPlayerYawMtx.setBase(2, forward);

        home.getBase(mAxisX, 0);
        home.getBase(mAxisY, 1);
        home.getBase(mAxisZ, 2);
        if (auto* sensor = frm::System::MotionSensor::getInstance())
            mInitialMotionMtx = sensor->getMotionMtx();
    }

    mPrevRotation = mRotation;
    mSampleIndex = 0;
    for (auto& speed : mRotateSpeedSamples)
        speed = 0.0f;
}

void DungeonRotateGyro::leave_() {
    if (mRotateHandle)
        ksys::snd::env::fadeChannel(*mRotateHandle);
}

void DungeonRotateGyro::loadParams_() {
    getStaticParam(&mSlerpRatio_s, "SlerpRatio");
    getStaticParam(&mIsUseInstParamSlerpRatio_s, "IsUseInstParamSlerpRatio");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mGyroSlerpRatio_m, "GyroSlerpRatio");
}

void DungeonRotateGyro::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
