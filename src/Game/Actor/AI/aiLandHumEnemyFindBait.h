#pragma once

#include "Game/Actor/AI/aiNavMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LandHumEnemyFindBait : public NavMove {
    SEAD_RTTI_OVERRIDE(LandHumEnemyFindBait, NavMove)
public:
    explicit LandHumEnemyFindBait(const InitArg& arg);
    ~LandHumEnemyFindBait() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
    void searchTargetPos() override;
    void updateTarget() override;
    void onMoveFinished() override;

private:
    void changeToNoticeChild();
    void changeToAnger();

    // static_param at offset 0x68
    const int* mRepathTime_s{};
    // dynamic_param at offset 0x70
    ksys::act::BaseProcLink* mTargetBait_d{};
    // static_param at offset 0x78
    const bool* mIsDropWeapon_s{};
    // static_param at offset 0x80
    const bool* mIsValidForceNeck_s{};
    // dynamic_param at offset 0x88
    bool* mIsNotice_d{};

    ksys::Timer mRepathTimer{0.0f, 0.0f};
    ksys::act::BaseProcLink mAngerTarget;
    f32 mAngerTimer{};
    s32 mMinAngerTime{};
    s32 mMaxAngerTime{};
    f32 mLookAtBaitAngleLR{};
    f32 mLookAtBaitAngleUD{};
};
KSYS_CHECK_SIZE_NX150(LandHumEnemyFindBait, 0xc8);

}  // namespace uking::ai
