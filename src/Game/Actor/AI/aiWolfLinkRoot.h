#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::ai {

class WolfLinkRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkRoot, ksys::act::ai::Ai)
public:
    explicit WolfLinkRoot(const InitArg& arg);
    ~WolfLinkRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

    /// Damage callback registered with event id 1.
    class DamageCallbackA : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackA, 0x28);

    /// Damage callback registered with event id 4; its body has not been decompiled yet.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        explicit DamageCallbackB(ksys::act::Actor* actor) { mBaseProcLink.acquire(actor, false); }

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        /// The actor that dealt the damage currently being processed.
        /* 0x28 */ ksys::act::BaseProcLink mBaseProcLink;
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x38);

    /// Returns whether the actor is submerged deep enough to switch to the water action.
    virtual bool shouldChangeToWaterAction();
    /// Returns whether the actor should switch to a reaction action.
    virtual bool shouldChangeToReaction();
    /// Switches to a reaction or water action if either is wanted, otherwise updates changeability.
    virtual void checkReactionOrWaterAction();
    /// Switches back to the normal action once the water action is no longer wanted.
    virtual void checkLeaveWaterAction();
    /// Switches back to the normal action when the current child has ended.
    virtual void changeToNormalOnChildEnd();
    /// Plays the appear action the first time, or the normal/reaction action afterwards.
    virtual void changeToInitialState();

    /// Changes to the "水中行動" (underwater action) child.
    void changeToWaterAction();
    /// Changes to the "通常行動" (normal action) child, targeting the actor's position.
    void changeToNormalAction();

protected:
    /// The movement direction used to compute the turn angle.
    /* 0x38 */ sead::Vector3f mPrevDir{0, 0, 0};
    /// Turn angle towards the movement direction, in degrees; negated when played on the AS.
    /* 0x44 */ ksys::VFRValue mTurnAngle;
    /// Only initialised by the decompiled code; its meaning is not known yet.
    /* 0x50 */ sead::Vector3f mSomeVector{0, 0, 0};
    /* 0x60 */ uking::act::IgnoreSmallHitDamageCallback mIgnoreSmallHitDamageCallback;
    /* 0x88 */ DamageCallbackA mDamageCallbackA;
    /* 0xb0 */ DamageCallbackB mDamageCallbackB;
    /* 0xe8 */ uking::act::WolfLink* mWolfLink = nullptr;
    /* 0xf0 */ const ksys::res::GParamListObjectWolfLink* mWolfLinkParam = nullptr;
    /// Set the first time changeToInitialState() plays the appear action.
    /* 0xf8 */ bool mInitialStateChanged = false;
};
KSYS_CHECK_SIZE_NX150(WolfLinkRoot, 0x100);

}  // namespace uking::ai
