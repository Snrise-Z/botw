#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking::ai {

class RailMoveObjectOneWay : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveObjectOneWay, ksys::act::ai::Ai)
public:
    explicit RailMoveObjectOneWay(const InitArg& arg);
    ~RailMoveObjectOneWay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void applyParams() override;

protected:
    void calc_() override;

    void changeToMove();
    void changeToStop();
    void moveAlongRail();
    void updateOnReachRailEnd();
    /// Snaps the current position to the target point when it is exactly on a rail point and clamps
    /// both positions to the rail's range.
    void updateStopPosition();

    // static_param at offset 0x38
    sead::SafeString mASKeyName_On_s{};
    // static_param at offset 0x48
    sead::SafeString mASKeyName_Off_s{};

    // 0x58
    ksys::map::Rail* mRail = nullptr;
    // 0x60
    s32 mNumPoints = 0;
    // 0x64
    f32 mCurPos = 0.0f;
    // 0x68
    f32 mTargetPos = 0.0f;
    // 0x6c
    u8 mDir = 0;
    // 0x6d
    u8 mBasicSig = 0;
    // 0x6e
    u8 mReachedEnd = 0;
};
KSYS_CHECK_SIZE_NX150(RailMoveObjectOneWay, 0x70);

}  // namespace uking::ai
