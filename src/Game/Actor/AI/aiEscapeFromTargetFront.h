#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EscapeFromTargetFront : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EscapeFromTargetFront, ksys::act::ai::Ai)
public:
    explicit EscapeFromTargetFront(const InitArg& arg);
    ~EscapeFromTargetFront() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the side of the target the actor should escape to.
    virtual s32 getEscapeSide();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mMaxTime_s{};
    // static_param at offset 0x40
    const int* mMinTime_s{};
    // static_param at offset 0x48
    const float* mFrontAngle_s{};
    // static_param at offset 0x50
    const bool* mUseCameraFrontByTargetPlayer_s{};
    f32 mElapsedTime{};

private:
    void getTargetFrontDir(sead::Vector3f* out) const;
};
KSYS_CHECK_SIZE_NX150(EscapeFromTargetFront, 0x60);

}  // namespace uking::ai
