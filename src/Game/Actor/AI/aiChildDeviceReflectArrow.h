#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiWithoutWeaponArrow.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// The arrow that is shot by a bow's child device and bounces back towards its launcher when it
/// is reflected.
class ChildDeviceReflectArrow : public WithoutWeaponArrow {
    SEAD_RTTI_OVERRIDE(ChildDeviceReflectArrow, WithoutWeaponArrow)
public:
    explicit ChildDeviceReflectArrow(const InitArg& arg);
    ~ChildDeviceReflectArrow() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    /// @returns whether the arrow was asked to move during this frame.
    virtual bool isReflectRequested();
    /// Asks the arrow to move to the position that was stored in mPos and to aim at the position
    /// that was stored in mTargetPos during the next calculation.
    virtual void setReflectRequested(bool requested);
    /// @returns how many times the arrow was launched from its launcher.
    virtual s32 getReflectCount();
    /// @returns the position the arrow is currently aiming at.
    virtual sead::Vector3f* getTargetPos();
    virtual void setTargetPos(const sead::Vector3f& pos);

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void onHit() override;
    f32 getAccel() override;
    f32 getAimSpeed() override;
    s32 getStickTime() override;
    bool isInShootState() override;
    bool checkAttackInfoHits(bool* hit_child_device, bool* hit_player) override;

    // static_param at offset 0x140
    const int* mReflectCountMax_s{};
    // static_param at offset 0x148
    const float* mReflectAimSpeed_s{};
    // static_param at offset 0x150
    const float* mReflectAccel_s{};

    // 0x158
    bool mReflectRequested{};
    /// Checked by handleMessage_ so that further reflect requests are ignored until calc_ has
    /// handled the pending one; nothing in the decompiled code sets it.
    // 0x159
    bool mIsReflectPending{};
    /// Whether the arrow aims at the target instead of being sent back to its launcher. Decides
    /// which acceleration, aim speed and sticking time the arrow uses.
    // 0x15a
    bool mIsShootingAtTarget{};
    /// How many times the arrow was launched from its launcher.
    // 0x15c
    s32 mReflectCount{};
    /// Speed of the actor when the reflect request was handled; mSpeedScale scales it to get the
    /// speed the arrow is shot with.
    // 0x160
    f32 mSpeed{};
    /// Scales mSpeed to get the speed the arrow is shot with.
    // 0x164
    f32 mSpeedScale{};
    /// Position the actor is moved to when a reflect request is handled.
    // 0x168
    sead::Vector3f mPos;
    /// Position the arrow is aimed at.
    // 0x174
    sead::Vector3f mTargetPos;
    // 0x180
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(ChildDeviceReflectArrow, 0x190);

}  // namespace uking::ai
