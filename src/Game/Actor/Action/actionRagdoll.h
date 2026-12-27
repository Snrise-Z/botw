#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Ragdoll : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(Ragdoll, ksys::act::ai::Action)
public:
    explicit Ragdoll(const InitArg& arg);
    ~Ragdoll() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Updates the character controller from the ragdoll's bone transforms.
    virtual void updateCharacterControllerFromRagdoll();
    /// Drops every weapon the actor is holding.
    virtual bool dropAllWeapons(const sead::Vector3f* velocity);
    /// Returns whether the ragdoll is lying on ground it can get up from.
    virtual bool isOnGetUpGround();
    /// Returns whether the ragdoll is ready to get up.
    virtual bool isReadyToGetUp();
    /// Whether the ragdoll reaction must be force-finished.
    virtual bool shouldForceFinish();
    /// Returns the configured force finish time, in frames.
    virtual s32 getForceFinishTime();
    /// Starts the ragdoll reaction.
    virtual void startRagdoll();
    /// Clears the character controller's contact state when the action is left.
    virtual void resetCharacterControllerOnLeave();
    /// Elapsed time of the ragdoll reaction, in frames.
    virtual s32 getTime();

protected:
    void calc_() override;
    void setCharacterControllerRagdollMode();

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const int* mInWaterDownTime_s{};
    // static_param at offset 0x30
    const int* mForceFinishTime_s{};
    // static_param at offset 0x38
    const int* mOnGroundDownTime_s{};
    // static_param at offset 0x40
    const int* mStartUpdateFriction_s{};
    // static_param at offset 0x48
    const float* mWeaponDropSpeedXZ_s{};
    // static_param at offset 0x50
    const float* mWeaponDropSpeedY_s{};
    // static_param at offset 0x58
    const float* mGetUpGroundAngle_s{};
    // static_param at offset 0x60
    const float* mForceEndWaterDepth_s{};
    // static_param at offset 0x68
    const bool* mIsWaitAS_s{};
    // static_param at offset 0x70
    const bool* mIsItemDrop_s{};
    // static_param at offset 0x78
    const bool* mIsCheckVibrate_s{};
    // static_param at offset 0x80
    sead::SafeString mASName_s{};
    // static_param at offset 0x90
    sead::SafeString mPosBaseRagdollRbName_s{};
    // static_param at offset 0xa0
    sead::SafeString mStableASName_s{};
    // static_param at offset 0xb0
    const sead::Vector3f* mDownBackCtrlOffset_s{};
    // static_param at offset 0xb8
    const sead::Vector3f* mDownFrontCtrlOffset_s{};
    // 0xc0: still-unnamed ragdoll runtime state; the block is only split here so that mState
    // lands at its original offset.
    u8 _c0[0x2c];
    // 0xec: ragdoll state written by subclasses (0 = falling, 1 = down, 2 = finished)
    s32 mState = -1;
    // 0xf0: still-unnamed ragdoll runtime state, split for the same reason as above
    u8 _f0[0x20];
    // aitree_variable at offset 0x110
    void* mCRBOffsetUnit_a{};
};

}  // namespace uking::action
