#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Damage/actDamageMgrNPC.h"
#include "Game/Actor/NPC/actNpcBase.h"
#include "Game/Actor/NPC/actPartsActorList.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actHorseRideInfo.h"
#include "Game/Actor/actNpcShopData.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorContactCollector.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class IkControllerBase;
}

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// NPC actor.
class NPC : public NPCBase {
    SEAD_RTTI_OVERRIDE(NPC, NPCBase)
public:
    explicit NPC(const ksys::act::BaseProc::CreateArg& arg);
    ~NPC() override;

    static NPC* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    /// Returns the NPC's parts actor list.
    ksys::act::ActorParts* getPartsActorList() final override { return &mPartsActorList; }

    /// Returns the NPC's shop data (prices and remaining stock of the items sold by the NPC).
    NpcShopData& getShopData() { return mShopData; }

    struct RideTarget;
    /// Returns the target the NPC's current ride AI asked it to move to, or null when there is
    /// none.
    RideTarget* getRideTarget() const { return mRideTarget; }

    /// The NPC's ride information.
    class RideInfo : public HorseRideInfo {
        SEAD_RTTI_OVERRIDE(RideInfo, HorseRideInfo)
    public:
        explicit RideInfo(ksys::act::Actor* owner) : HorseRideInfo(owner) {}

        /* 0x38 */ ksys::act::BaseProcLink mField_38;
    };
    KSYS_CHECK_SIZE_NX150(RideInfo, 0x48);

    /// A position and rotation the NPC's AI asked it to move to. The ride AIs store the address of
    /// their own copy in mRideTarget while they are running.
    struct RideTarget {
        /* 0x00 */ sead::Vector3f mPos;
        /* 0x0c */ sead::Vector3f mRot;
    };
    KSYS_CHECK_SIZE_NX150(RideTarget, 0x18);

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;
    bool startPreparingForPreDelete_() override;

    void postCalcEnd() override;
    void onModelOpacityApplied(f32 opacity) override;
    void onDeleteRequested_(DeleteReason reason) override;
    void requestNoticeUIState(s32 state, f32 duration) override;
    s32 getNoticeUIState() const override;
    ksys::act::ActorWeapons* getWeapons() override;
    void* getIkController() override;
    ksys::act::ActorContactCollector* getContactCollector() override;
    ksys::act::IDamageManager* getDamageMgr() override;

    virtual bool equipWeapon(s32 slot, ksys::act::WeaponBase* weapon, bool delegate_damage,
                             bool drop_pending);
    bool dropWeapon(s32 slot, const sead::Vector3f* pos, bool spins, bool from_hand,
                    void* drop_params, bool flag);
    bool dropAllWeapons(const sead::Vector3f* pos, bool spins, bool from_hand, void* drop_params,
                        bool flag);
    void requestEquippedWeaponAction(s32 slot, const Weapon::ActionRequest& request);
    void forwardEventJoinRequest(void* request) override;
    bool isAnyEquippedWeaponFading();
    bool areAllEquippedWeaponsSpecialJobType();
    void setEquippedWeaponsJobsPaused(bool paused);
    void syncEquippedWeaponsPhysicsFromMtx();
    void updateEquippedWeaponMatrices();
    bool hasEquippedShield();
    bool isHoldingShield();

    /// Loads the NPC's curve speed parameters from the NPC's curve speed resource.
    void loadCurveSpeedParams(sead::Heap* heap);
    f32 getCurveSpeed(const sead::SafeString& as_name) const;

    enum class LookAtType : s32 { None, Player, Actor, Position, RelativePosition };
    bool setLookAt(bool enabled, LookAtType type, const sead::Vector3f& offset,
                   ksys::act::BaseProcLink* target, const sead::Vector3f& pos);
    bool clearLookAt(bool enabled);

private:
    /// Requires at least one equipped weapon (0x7100020f44).
    bool areAllEquippedWeaponsJobsPaused();
    void applyModelOpacityToMii(f32 opacity);

    /// Set once the NPC has started riding the actor linked by mRideActorLink, either by attaching
    /// itself to that actor's rideable component or through its ride information.
    static constexpr u32 cFlagRideActorAttached = 1 << 16;

    /// A named speed parameter of the NPC's curve speed table.
    struct CurveSpeedParam {
        /* 0x00 */ sead::SafeString mName;
        /* 0x10 */ f32 mSpeed = 0.0f;
    };
    KSYS_CHECK_SIZE_NX150(CurveSpeedParam, 0x18);

    /// A link to another actor together with two flags.
    struct ProcLinkSlot {
        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ u16 mField_10 = 0;
        /* 0x12 */ u8 mFlag = 0;
    };
    KSYS_CHECK_SIZE_NX150(ProcLinkSlot, 0x18);

    /* 0xc78 */ ActorAtk mActorAtk;
    /// Created lazily by prepareInit_ when the NPC can contact other actors.
    /* 0xcf8 */ ksys::act::ActorContactCollector* mContactCollector = nullptr;
    /* 0xd00 */ ksys::act::ActorWeapons mWeapons;
    /* 0xda0 */ DamageMgrNPC mDamageMgr;
    /* 0xe30 */ ksys::act::BaseProcLink mField_e30;
    /* 0xe40 */ sead::Matrix34f mField_e40 = sead::Matrix34f::ident;
    /* 0xe70 */ sead::Vector3f mField_e70 = sead::Vector3f::zero;
    /* 0xe7c */ sead::Vector3f mField_e7c = sead::Vector3f::zero;
    /* 0xe88 */ u32 mField_e88 = 0;
    /* 0xe8c */ u16 mField_e8c = 0;
    /// Back-pointer to this NPC.
    /* 0xe90 */ NPC* mSelf = this;
    /* 0xe98 */ ProcLinkSlot mProcLinkSlots[6]{};

    /// The NPC's ride info.
    /* 0xf28 */ RideInfo mRideInfo;

public:
    /// Link to the actor the NPC rides (its mount); the NPC asks it to chase the NPC while it is
    /// on its way back to its rest position.
    /* 0xf70 */ ksys::act::BaseProcLink mRideActorLink;
    /// Target the NPC's current ride AI asked it to move to, or null when there is none.
    /* 0xf80 */ RideTarget* mRideTarget = nullptr;

private:
    /// The NPC's shop data.
    /* 0xf88 */ NpcShopData mShopData;
    /* 0xfa8 */ PartsActorList mPartsActorList;
    /* 0xfc8 */ ksys::act::BaseProcLink mField_fc8;
    /* 0xfd8 */ ksys::act::BaseProcLink mField_fd8;

public:
    static constexpr u32 cFlagAsleep = 1 << 19;
    static constexpr u32 cFlagAwakened = 1 << 20;
    static constexpr u32 cFlagSleepingOnBed = 1 << 21;
    static constexpr u32 cFlagWanderPathIndexSet = 1 << 22;
    /* 0xfe8 */ u32 mFlags = 0;

private:
    /* 0xfec */ u32 _fec;
    /* 0xff0 */ sead::FixedSafeString<32> mField_ff0;

public:
    /// The schedule AI that reached its destination. Cleared on departure and on entering wander.
    /* 0x1028 */ sead::SafeString mArrivedScheduleName;

    /// Rank of the enemy that attacked the NPC, used by CheckRankOfEnemyAttackedNPC.
    /* 0x1038 */ s32 mAttackingEnemyRank = 0;

private:
    /* 0x103c */ u32 _103c;
    /* 0x1040 */ u64 _1040;

public:
    /// State the traveler AIs read (together with the terror level) while deciding whether the NPC
    /// may stay in its rest position. A value of 4 is the ordinary state.
    /* 0x1048 */ u32 mState = 4;

    /// Positive while returning to a scheduled action after an interaction. NPCMove uses the
    /// node's ReturnActionTimeAfterTalk to decide when to restore the destination posture.
    /* 0x104c */ s32 mScheduleReturnState = 0;
    /// Cleared by schedule reaction types 1, 2 and 6, independently of the sense sensor.
    /* 0x1050 */ u8 mScheduleReactionEnabled = 1;

private:
    /* 0x1051 */ u8 _1051[3];
    /* 0x1054 */ s32 mNoticeUIState = 0;
    /* 0x1058 */ s32 mRequestedNoticeUIState = -1;
    /* 0x105c */ f32 mRequestedNoticeUIDuration = 0.0f;

public:
    /// Non-zero while the NPC must not equip a weapon.
    /* 0x1060 */ s32 mWeaponEquipState = 2;

private:
    /// Reset for five frames when an AS event changes an equipped weapon slot's active state.
    /* 0x1064 */ ksys::Timer mWeaponSwitchTimer{-1.0f, -1.0f, 0.0f};

public:
    /* 0x1070 */ s32 mScheduleReactionType = 0;

private:
    /* 0x1074 */ f32 mBackPackOpacity = 0.0f;
    /* 0x1078 */ f32 mGlassesOpacity = 0.0f;
    /* 0x107c */ f32 mHatOpacity = 0.0f;
    /* 0x1080 */ ksys::Timer mHatFadeTimer;
    /* 0x108c */ f32 _108c = 5.0f;
    /* 0x1090 */ f32 _1090 = 5.0f;
    /* 0x1094 */ f32 _1094 = -1.0f;
    /* 0x1098 */ u32 _1098;
    /* 0x109c */ u32 _109c;
    /* 0x10a0 */ u32 _10a0;

public:
    /// Y position that postCalc uses as a height reference; the warp actions store the warp
    /// destination's Y here.
    /* 0x10a4 */ f32 mWarpDestY = 0;

private:
    /* 0x10a8 */ u64 _10a8;
    /* 0x10b0 */ sead::Buffer<CurveSpeedParam> mCurveSpeedParams;
    /* 0x10c0 */ u64 _10c0 = 0;
    /* 0x10c8 */ u32 _10c8 = 0;
    /* 0x10cc */ u32 _10cc;
    /* 0x10d0 */ u64 _10d0 = 0;
    /* 0x10d8 */ u32 _10d8 = 0;
    /* 0x10dc */ u32 _10dc;
    /* 0x10e0 */ ksys::phys::IkControllerBase* mIkController = nullptr;
    /* 0x10e8 */ sead::Matrix34f mField_10e8 = sead::Matrix34f::ident;
    /* 0x1118 */ sead::Vector2f mField_1118{1.0f, 1.0f};
    /* 0x1120 */ sead::Vector2f mField_1120{1.0f, 1.0f};
    /* 0x1128 */ sead::Vector2f mField_1128{1.0f, 1.0f};
    /* 0x1130 */ u64 _1130 = 0;
    /* 0x1138 */ u64 _1138 = 0;
    /* 0x1140 */ u32 _1140 = 0;
    /* 0x1144 */ u32 _1144;
    /* 0x1148 */ ksys::phys::MaterialMask mMaterialMask_1148{0u};
    /* 0x1160 */ ksys::phys::MaterialMask mMaterialMask_1160{0u};
    /* 0x1178 */ u64 _1178 = 0;
    /* 0x1180 */ u64 _1180 = 0;
    /* 0x1188 */ u64 _1188 = 0;
    /* 0x1190 */ u64 _1190 = 0;
    /* 0x1198 */ u64 _1198 = 0;
    /* 0x11a0 */ u64 _11a0 = 0;
    /* 0x11a8 */ u32 _11a8 = 2;
    /* 0x11ac */ u8 _11ac = 6;
    /* 0x11ad */ u8 _11ad[3];
    /* 0x11b0 */ ksys::act::BaseProcLink mField_11b0;
    /* 0x11c0 */ u16 _11c0 = 0;
    /* 0x11c2 */ u8 _11c2[6];
    /* 0x11c8 */ bool mLookAtEnabled = false;
    /* 0x11cc */ LookAtType mLookAtType = LookAtType::None;
    /// Added to the player or linked actor's position.
    /* 0x11d0 */ sead::Vector3f mLookAtOffset = sead::Vector3f::zero;
    /* 0x11dc */ u32 _11dc;
    /* 0x11e0 */ ksys::act::BaseProcLink mLookAtLink;
    /// Absolute target or a displacement relative to this NPC's position.
    /* 0x11f0 */ sead::Vector3f mLookAtPos = sead::Vector3f::zero;
    /* 0x11fc */ u32 _11fc;
};
KSYS_CHECK_SIZE_NX150(NPC, 0x1200);

/// Tests the NPC's UMii race (0x7100712444).
bool isZoraNPC(ksys::act::Actor* actor);

/// Tests the NPC's current animation for locomotion (0x7100712ad8).
bool npcIsPlayingMoveAS(ksys::act::Actor* actor);

/// Disables Talk/LockOn or restores them according to the actor's schedule (0x71007130bc).
void setTalkAndLockOnEnabled(ksys::act::Actor* actor, bool enabled);

/// Selects the equipped weapon's profile as the NPC's weapon AS key (0x7100712e00).
bool npcSetWeaponProfileASKey(ksys::act::Actor* actor);

/// Returns the AS key for the posture selected by the current schedule node (0x710071300c).
const sead::SafeString& getNPCPostureASKeyString(s32 posture);

/// Returns whether the NPC accessed by @a accessor can guard with its shield.
bool accNpcCanGuardWithShield(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns whether the accessed NPC has a nonempty current schedule node name (0x7100023244).
bool accNpcHasCurrentScheduleNode(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns whether the NPC accessed by @a accessor has NPC flag bit 2000 set.
/// The body (0x7100022fd0) has not been decompiled yet; only its signature is known.
bool accIsNpcWithFlagBit2000(const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
