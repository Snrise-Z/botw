#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionASController.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Drives the attack animation state machine and reports the end of the attack AS.
class AttackASController : public ASController {
    SEAD_RTTI_OVERRIDE(AttackASController, ASController)
public:
    explicit AttackASController(ksys::act::ai::ActionBase* owner);
    ~AttackASController() override = default;

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    /// Reads the weapon index the controller should attack with from its params.
    virtual void loadWeaponIdxParam();
    /// Returns the animation sequence slot the attack uses.
    virtual s32 getASSlot();
    /// Starts the attack animation @a as_name with the weapon @a weapon_idx. @a is_continuation
    /// selects the continuation attack type for follow-up hits.
    virtual void startAttackAS(s32 weapon_idx, const sead::SafeString& as_name,
                               bool is_continuation);
    virtual bool checkAttackStartASEvent(const sead::SafeString& as_name);
    virtual bool checkAttackEndASEvent();

public:
    /// The base controller uses WeaponIdx; AttackPartBind uses DynWeaponIdx instead.
    /* 0x18 */ int* mWeaponIdx{};
    // static_param "JustAvoidAngle"
    /* 0x20 */ const f32* mJustAvoidAngle_s{};
    // static_param "JustAvoidBackDist"
    /* 0x28 */ const f32* mJustAvoidBackDist_s{};
    // static_param "JustAvoidSideDist"
    /* 0x30 */ const f32* mJustAvoidSideDist_s{};
    // static_param "IsNoRodAttack"
    /* 0x38 */ const bool* mIsNoRodAttack_s{};
    // static_param "IsNoColRodAttack"
    /* 0x40 */ const bool* mIsNoColRodAttack_s{};
    // static_param "IsIgnoreSmallHit"
    /* 0x48 */ const bool* mIsIgnoreSmallHit_s{};
    // static_param "RodAttackDelayTime"
    /* 0x50 */ const int* mRodAttackDelayTime_s{};
    /// Attack direction type passed to the attack-with-direction routines; bit 0 is the normal
    /// attack and higher bits request extra behaviour.
    /* 0x58 */ u32 mAttackType{1};
    /* 0x60 */ uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
    /// Set once an attack AS has been started, so subsequent attacks use the continuation type.
    /* 0x88 */ bool mIsAttackStarted{};
    /// Whether the rod direction is corrected when the attack AS is played.
    /* 0x89 */ bool mIsRodDirHosei{};
};
KSYS_CHECK_SIZE_NX150(AttackASController, 0x90);

/// Reads a static parameter on the controller's owning action.
bool loadStaticParam(ASController* controller, const s32** value, const sead::SafeString& key);
bool loadStaticParam(ASController* controller, const f32** value, const sead::SafeString& key);
bool loadStaticParam(ASController* controller, const bool** value, const sead::SafeString& key);

/// Reads the dynamic int param @a key into @a value on @a controller's owning action.
/// The body (0x71002a5908) has not been decompiled yet; only its signature is known.
bool loadDynamicIntParamHelper(ASController* controller, int** value, const sead::SafeString& key);

}  // namespace uking::action
