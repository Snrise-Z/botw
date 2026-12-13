#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

class PlayerWaterFall : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerWaterFall, ksys::act::ai::Ai)
public:
    explicit PlayerWaterFall(const InitArg& arg);
    ~PlayerWaterFall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isFailed() const override;
    bool isChangeable() const override;

protected:
    sead::FixedSafeString<32> mName{""};  // 0x38

    sead::Vector3f mFrontDir{0, 0, 0};   // 0x70
    sead::Vector3f mTargetPos{0, 0, 0};  // 0x7c

    ksys::map::Rail* mRail{};  // 0x88

    /// Character controller motion type saved on enter and restored on leave.
    u32 mSavedMotionType{};  // 0x90
};
KSYS_CHECK_SIZE_NX150(PlayerWaterFall, 0x98);

}  // namespace uking::ai
