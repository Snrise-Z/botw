#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class WithoutWeaponArrow : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WithoutWeaponArrow, ksys::act::ai::Ai)
public:
    explicit WithoutWeaponArrow(const InitArg& arg);
    ~WithoutWeaponArrow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Switches to the shoot child @a child_name after setting up its parameters, placing the arrow
    /// at the actor's position and giving it @a velocity as its first speed.
    /// @param is_shoot_by_player whether the arrow was shot by the player
    virtual void shoot(const sead::Vector3f& velocity, bool is_shoot_by_player,
                       const char* child_name);

    /// Called when the arrow hits something.
    virtual void onHit();

    /// Switches to the explosion child.
    virtual void explode();

    /// Checks the hits recorded in the actor's attack info list.
    /// @param hit_special_actor set when a hit on a special actor was found
    /// @param hit_player set when a hit on the player was found
    /// @returns whether the attack info list contains any hit on a valid actor
    virtual bool checkAttackInfoHits(bool* hit_special_actor, bool* hit_player);

    /// @returns whether the arrow should explode.
    virtual bool shouldExplode();

    /// @returns whether the arrow sticks to whatever it hits.
    virtual bool shouldStick();

    /// Deletes the arrow if it should be deleted, otherwise puts it to sleep.
    virtual void deleteOrSleep();

    /// @returns the attack attribute that is passed to the children.
    virtual s32 getAtAttr();

    virtual f32 getAccel();
    virtual f32 getAimSpeed();
    virtual s32 getAttackPower();
    virtual s32 getAtMinDamage();

    /// @returns whether the arrow has already hit something and been reflected.
    virtual bool hasReflected();

    virtual s32 getStickTime();

    /// @returns whether the current child is the shoot child.
    virtual bool isInShootState();

    // static_param at offset 0x38
    const int* mAtAttr_s{};
    // static_param at offset 0x40
    const int* mStickTime_s{};
    // static_param at offset 0x48
    const float* mAccel_s{};
    // static_param at offset 0x50
    const float* mAimSpeed_s{};
    // static_param at offset 0x58
    const float* mFallAccel_s{};
    // static_param at offset 0x60
    const float* mFallAimSpeed_s{};
    // static_param at offset 0x68
    const float* mGravity_s{};
    // static_param at offset 0x70
    const float* mAtRange_s{};
    // static_param at offset 0x78
    const float* mAtImpulse_s{};
    // static_param at offset 0x80
    const float* mAtImpact_s{};
    // static_param at offset 0x88
    const float* mReflectDamageRate_s{};
    // static_param at offset 0x90
    const bool* mCanReflect_s{};
    // static_param at offset 0x98
    const bool* mIsReflectToParent_s{};
    // static_param at offset 0xa0
    const bool* mIsDelete_s{};
    // static_param at offset 0xa8
    const bool* mIsBreakIceBlock_s{};
    // static_param at offset 0xb0
    const bool* mIsAtHitPlayerIgnore_s{};
    // static_param at offset 0xb8
    const bool* mIsDeleteAtHit_s{};
    // static_param at offset 0xc0
    sead::SafeString mBindNodeName_s{};
    // static_param at offset 0xd0
    sead::SafeString mCallHitSEKey_s{};
    // static_param at offset 0xe0
    const sead::Vector3f* mReflectOffset_s{};
    // static_param at offset 0xe8
    const sead::Vector3f* mRotOffset_s{};
    // static_param at offset 0xf0
    const sead::Vector3f* mTransOffset_s{};
    // map_unit_param at offset 0xf8
    const int* mAtMinDamage_m{};
    // map_unit_param at offset 0x100
    const int* mAttackPower_m{};

    /// Counts down while the arrow is stuck in something; started in onHit().
    // 0x108
    ksys::Timer mStickTimer;
    /// Set by the message that carries the initial shot parameters; while the arrow is held and
    /// this is set, calc_ shoots it immediately.
    // 0x114
    bool mIsShotRequested{true};
    /// Set once the arrow has hit something and has been reflected.
    // 0x115
    bool mHasReflected{};
    /// Whether the actor that holds the arrow exists.
    // 0x116
    bool mHasParent{};
    /// Speed the arrow is shot with as "FirstSpeed".
    // 0x118
    sead::Vector3f mFirstSpeed{};
    /// Position of the actor that holds the arrow.
    // 0x124
    sead::Vector3f mParentPos{};
    /// Position the arrow was shot from; calc_ compares the distance to the actor's position
    /// against mAtRange_s.
    // 0x130
    sead::Vector3f mShootPos{};
    /// Attack attribute; initialised from mAtAttr_s in enter_ and passed to the children.
    // 0x13c
    s32 mAtAttr{1};
};
KSYS_CHECK_SIZE_NX150(WithoutWeaponArrow, 0x140);

}  // namespace uking::ai
