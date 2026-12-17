#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys {
namespace eco {
enum class WeaponModifier;
}
}  // namespace ksys

namespace ksys::act {

class BaseProcHandle;
class InstParamPack;

/// Returns the weapon modifier to use when scaling the weapon called @a unit_config_name.
/// @param judge_type the "SharpWeaponJudgeType" of the placement object; only the value 1
///                   randomly upgrades the weapon to a blue modifier.
/// @param unit_config_name the name of the weapon actor.
eco::WeaponModifier getRandomWeaponModifier(s32 judge_type,
                                            const sead::SafeString& unit_config_name);

/// Creates the weapon actor called @a name at @a mtx.
/// @param sleep_after_init whether the actor should be put to sleep after it has been created.
/// @param no_display whether the actor should be created without a display ("@ND").
/// @param life the actor's life; -1 uses the value from the actor parameter file.
/// @param params optional extra instance parameters to add to the created actor.
/// @param scale the actor's scale ("@S").
Actor* createWeaponND(const char* name, const sead::Matrix34f& mtx, sead::Heap* heap,
                      bool sleep_after_init, bool no_display, s32 life, InstParamPack* params,
                      f32 scale);

class WeaponBase : public Actor {
    SEAD_RTTI_OVERRIDE(WeaponBase, Actor)
public:
    explicit WeaponBase(const BaseProc::CreateArg& arg);
    ~WeaponBase() override;

    void onEnterCalcInit() override;

    bool areExtraActorsReady() const;
    bool hasCanPullGiantObjectTag();

    /// Describes an action that an equipped weapon should perform on a later frame.
    /// The individual meaning of @a attack_flag0 through @a attack_flag4 is not known yet; all
    /// decompiled callers pass the same values (1, 1, 0, 1 and 0 respectively).
    struct PendingData {
        s32 action;        // 0x00
        s32 action_arg;    // 0x04
        f32 value;         // 0x08
        f32 rate;          // 0x0c
        s32 dir_type;      // 0x10
        u8 flag;           // 0x14
        s32 attack_flag0;  // 0x18
        s32 attack_flag1;  // 0x1c
        s32 attack_flag2;  // 0x20
        s32 attack_flag3;  // 0x24
        u8 attack_flag4;   // 0x28
    };

    void spawnExtraActor1();
    void spawnExtraActor2();

    static void requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                         f32 scale, sead::Heap* heap,
                                         ksys::act::BaseProcHandle* handle, s32 life,
                                         ksys::act::InstParamPack* params, s32 task_lane_id);

    bool isHeldByEnemy() override;
    virtual Actor* getParentActor();
    virtual bool hasParentActor_();
    virtual bool hasParentActor();
    virtual bool isParentEqualToById(BaseProc* proc);
    virtual bool isParentEqual(const BaseProcLink& link);
    virtual void m153();
    virtual void m154();
    virtual void m155();
    virtual void m156();
    /// @return whether the weapon is held by the player (i.e. its parent is a player actor).
    virtual bool isParentPlayer();
    virtual void m158();
    virtual const sead::SafeString& m159() const;
    virtual const sead::SafeString& m160() const;
    virtual bool m161() const;
    virtual void m162();
    virtual void m163();
    virtual void m164();
    virtual void m165();
    virtual void m166();
    virtual void m167();
    virtual void m168();
    virtual void m169();
    virtual void m170();
    virtual void m171();
    virtual void m172();
    virtual bool equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name,
                       bool a, bool b);
    /// Unequips the weapon from its parent actor and clears its parent link.
    virtual bool unequip();
    /// Drops the weapon, detaching it from its parent actor and queueing it for the physical
    /// drop at @a pos.
    virtual bool drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d);
    virtual void m176();
    virtual void m177();
    virtual void m178();
    virtual void m179();
    virtual void m180();
    virtual void m181();
    virtual bool m182();
    virtual bool m183();
    virtual bool isBowChargeActive();
    virtual bool m185();
    virtual bool m186();
    virtual bool m187();
    virtual bool isUnequipping();
    virtual bool m189();
    virtual bool m190();
    virtual bool m191();
    virtual bool m192();
    virtual bool m193();
    virtual bool m194();
    virtual bool m195();
    virtual bool m196();
    virtual bool m197();
    virtual void m198();
    virtual bool m199_drop();
    virtual void m200();
    virtual void m201();
    virtual void m202(bool on);
    virtual bool m203();
    virtual bool m204();
    virtual bool m205();
    virtual void m206();
    virtual void m207();
    virtual void m208();
    virtual void m209(sead::Vector3f& vec);
    virtual bool m210();
    virtual void m211();
    virtual void m212();
    virtual void m213();
    virtual void m214();
    virtual void m215();
    virtual void m216();
    virtual void m217();
    virtual void m218();
    virtual bool m219();
    virtual void m220();
    virtual phys::RigidBody* m221();
    virtual void m222();
    virtual void m223();
    // Keeps Actor::getScale() visible next to the out-parameter overload.
    using Actor::getScale;
    /// Writes the scale the weapon is displayed with into @a out_scale. The default is unscaled.
    virtual void getScale(sead::Vector3f& out_scale);
    virtual bool m225();
    virtual bool m226();
    virtual void m227();
    virtual void m228();
    virtual void m229();
    virtual void m230();
    virtual void m231();
    virtual void m232();
    virtual void m233();
    virtual void m234();
    /// @return whether the weapon is a bow.
    virtual bool isBow();
    virtual bool isThrowingWeapon();
    virtual void m237();
    virtual void m238();
    virtual bool m239();
    virtual void m240();
    virtual void m241();
    virtual void m242();
    virtual void m243();
    virtual void m244();
    virtual void m245();
    virtual void m246();
    virtual void m247();
    virtual void m248();
    virtual void m249(const sead::Matrix34f& mtx, Actor* actor);
    virtual void m250();

protected:
    void onEnterDelete_() override;

    // Helpers that are not part of the public interface.
    void x_0();

public:
    // Used by actions that only hold a plain Actor pointer.
    void setVelocity(sead::Vector3f& vec);
    void setAngularVelocity(sead::Vector3f& vec);

protected:
    bool drop_(const sead::Vector3f& pos, const sead::Vector3f& vel, bool param);

public:
    /* 0x840 */ sead::CriticalSection mCS;
    /* 0x880 */ BaseProcLink _880;
    /* 0x890 */ BaseProcLink _890;
    /* 0x8a0 */ sead::FixedSafeString<32> _8a0;
    /* 0x8d8 */ sead::FixedSafeString<32> _8d8;
    /// The velocity to give the weapon when it is released.
    /* 0x910 */ sead::Vector3f mDropVelocity{0, 0, 0};
    /* 0x91c */ s32 _91c = -1;
    /// Attachment state: 1 while unequipping, 2 while held, 0xff while not attached.
    /* 0x920 */ u8 mState = 0xff;
    /// Set while the parent actor is responsible for this weapon's damage calculation.
    /* 0x921 */ bool mDamageCalcDelegatedToParent = false;
    /// Drop request flags, filled in by the request*Drop helpers and read by m199_drop().
    /* 0x922 */ bool mDropFromHand = false;
    /* 0x923 */ bool _923 = false;
    /* 0x924 */ bool mDropSpins = false;
    /* 0x925 */ bool mDropPending = false;
    /// The position the weapon is snapped to when dropped.
    /* 0x928 */ sead::Vector3f mDropPos{0, 0, 0};
    /* 0x934 */ bool mPorchDrop = false;
    /* 0x935 */ bool mThrowWithRawVelocity = false;
    /* 0x936 */ bool mDropAtPos = false;
    /* 0x938 */ BaseProcLink mParentLink;
    /* 0x948 */ BaseProcLink _948;
    /* 0x958 */ BaseProcLink mExtraActorLink;
    /* 0x968 */ sead::FixedSafeString<32> _968;
    /* 0x9a0 */ sead::FixedSafeString<32> _9a0;
    /* 0x9d8 */ u64 _9d8 = 0;
    /* 0x9e0 */ u64 _9e0 = 0;
    /* 0x9e8 */ u64 _9e8 = 0;
    /* 0x9f0 */ s32 _9f0 = -1;
    /* 0x9f4 */ sead::BitFlag8 mFlags;
    /* 0x9f8 */ s32 _9f8 = -1;
    /* 0xa00 */ ModelBindInfo mModelBindInfo;
    /* 0xaa0 */ BaseProcHandle mExtraActorHandle;
    /* 0xab0 */ u8 _ab0 = 0;
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

}  // namespace ksys::act
