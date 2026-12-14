#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class CurveMoveToTargetBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CurveMoveToTargetBase, ksys::act::ai::Action)
public:
    explicit CurveMoveToTargetBase(const InitArg& arg);
    ~CurveMoveToTargetBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void onStartMove() = 0;
    virtual void updateMovePos(sead::Vector3f& pos, f32 dist) = 0;
    virtual void getTargetPos(sead::Vector3f* pos) const = 0;
    virtual f32 getJumpHeight(const sead::Vector3f& from, const sead::Vector3f& to) const;

    // static_param at offset 0x20
    const float* mMaxHeight_s{};
    // static_param at offset 0x28
    const float* mTimeScale_s{};
    // static_param at offset 0x30
    const bool* mIsDebugDrawTargetPos_s{};
    // 0x38
    ksys::Timer mTimer;
    // 0x44
    sead::Vector3f mStartPos = sead::Vector3f::zero;
    // 0x50
    f32 mBaseHeight{};
    // 0x54
    f32 mAngle{};
    // 0x58
    f32 mMoveSpeed{};
    // 0x5c
    f32 mVSpeed{};
    // 0x60
    f32 mElapsedTime{};
    // 0x64
    f32 mPrevElapsedTime{};
};
KSYS_CHECK_SIZE_NX150(CurveMoveToTargetBase, 0x68);

}  // namespace uking::action
