#pragma once

#include "Game/Actor/AI/aiSiteBossReflectArrowRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossArrowRainAttack : public SiteBossReflectArrowRoot {
    SEAD_RTTI_OVERRIDE(SiteBossArrowRainAttack, SiteBossReflectArrowRoot)
public:
    explicit SiteBossArrowRainAttack(const InitArg& arg);
    ~SiteBossArrowRainAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToChildDeviceShoot() override;
    void changeToShootArrow() override;
    void onAllArrowsShotMaybe() override;
    bool canContinueShooting() override;
    void getTargetPos(sead::Vector3f* pos) override;
    bool isAllArrowsShot() override;
    f32 getChildDeviceSearchAngle() override;

    bool mChildDevicesLaunched{};
    bool mSuppressArrowRainMessage{};
    ksys::Timer mLaunchTimer;
};
KSYS_CHECK_SIZE_NX150(SiteBossArrowRainAttack, 0x520);

}  // namespace uking::ai
