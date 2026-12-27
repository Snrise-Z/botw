#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(HorseRideEnemyNormal, EnemyNormal)
public:
    explicit HorseRideEnemyNormal(const InitArg& arg);
    ~HorseRideEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    void resetAwarenessRange() override;
    void enlargeAwarenessRange() override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;

protected:
    // static_param at offset 0x3d0
    const float* mSightAwarenessScale_s{};
};
KSYS_CHECK_SIZE_NX150(HorseRideEnemyNormal, 0x3d8);

}  // namespace uking::ai
