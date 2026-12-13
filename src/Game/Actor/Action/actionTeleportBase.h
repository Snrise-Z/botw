#pragma once

#include <math/seadVectorFwd.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class TeleportBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TeleportBase, ksys::act::ai::Action)
public:
    explicit TeleportBase(const InitArg& arg);
    ~TeleportBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    sead::Vector3f* getTargetPosParam() const;
    void moveToPosAndFaceLookAtPos(sead::Vector3f* pos, sead::Vector3f* look_at_pos);

    virtual sead::Vector3f* getTargetPos();
    virtual sead::Vector3f* getTeleportPos();
    virtual sead::Vector3f* getLookAtPos();
    virtual s32 getWaitTimeRand();
    virtual void updateTeleportPos();
    virtual void onTeleportEnd();

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mWaitTime_s{};
    // static_param at offset 0x28
    const int* mTimeRand_s{};
    // static_param at offset 0x30
    const bool* mIsUseChangePos_s{};
    // static_param at offset 0x38
    const bool* mIsLifeGageKeep_s{};
    // static_param at offset 0x40
    sead::SafeString mEffectName_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58: counts down the wait time before the actor is moved.
    ksys::Timer mWaitTimer{0.0f, 0.0f, -1.0f};
    // 0x64
    s32 _64{1};
    // 0x68
    s32 _68{};
    // 0x6c
    bool _6c{};
    // 0x6d
    bool _6d{true};
    // 0x6e
    bool _6e{true};
    // 0x70: state machine index used by calc_().
    s32 mState{};
};

}  // namespace uking::action
