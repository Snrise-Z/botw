#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class InterestNeckControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(InterestNeckControl, ksys::act::ai::Behavior)
public:
    explicit InterestNeckControl(const InitArg& arg);
    ~InterestNeckControl() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const bool* mIgnorePlayerByTimePass{};
    /* 0x30 */ f32 mIgnorePlayerTime{};
    /* 0x34 */ f32 mCancelIgnorePlayerTime{};
    /* 0x38 */ f32 mOriginalSightAngle{-1.0f};
    /* 0x3c */ s32 mStartupFrames{};
    /* 0x40 */ ksys::Timer mIgnorePlayerTimer;
    /* 0x4c */ ksys::Timer mCancelIgnorePlayerTimer;
};
KSYS_CHECK_SIZE_NX150(InterestNeckControl, 0x58);

}  // namespace uking::behavior
