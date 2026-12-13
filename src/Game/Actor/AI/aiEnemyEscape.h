#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyEscape, ksys::act::ai::Ai)
public:
    explicit EnemyEscape(const InitArg& arg);
    ~EnemyEscape() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    void resetTimers();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x40
    const int* mTumbleTime_s{};
    // static_param at offset 0x48
    const int* mTumbleRand_s{};
    // static_param at offset 0x50
    const int* mEscapeTime_s{};
    // static_param at offset 0x58
    const int* mEscapeRand_s{};
    // static_param at offset 0x60
    const float* mEscapeDist_s{};
    // 0x68
    ksys::Timer mTumbleTimer{0.0f, 0.0f};
    // 0x74
    bool mTumbled{};
    // 0x78
    ksys::Timer mEscapeTimer{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(EnemyEscape, 0x88);

}  // namespace uking::ai
