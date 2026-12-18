#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"
#include "Game/Actor/Action/actionMessageSenderRepairParts.h"
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// AI of a Stal part actor: it keeps a link to the enemy that owns the part, notices the target
/// the enemy reports to it, moves/jumps back to a position next to the enemy and asks it to repair
/// the part.
class StalPartNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StalPartNormal, ksys::act::ai::Ai)
public:
    explicit StalPartNormal(const InitArg& arg);
    ~StalPartNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

    /// Resets the part link if the head or arm part actor of the linked actor is already filled.
    void resetLinkIfPartSlotFilled();

    void changeToNotice();
    void changeToMoveChild();
    void changeToJumpChild();

protected:
    /// Acquires the part actor and changes to @a name with the part's target position as a
    /// dynamic parameter.
    KSYS_ALWAYS_INLINE void changeToChild(const char* name) {
        ksys::act::ai::InlineParamPack pack;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mPartLink, &accessor);

        sead::Vector3f targetPos = accessor.getActorMtx() * *mTgtOffset_s;
        pack.addVec3(targetPos, "TargetPos", -1);
        changeChild(name, &pack);
    }

    /// Restores the physics handler, clears the part link and changes to the "待機" child.
    KSYS_ALWAYS_INLINE void resetToWaitChild() {
        uking::act::restorePhysicsGroupHandler(getActor());
        mPartLink.reset();
        changeChild("待機", nullptr);
    }

    // static_param at offset 0x38; nothing in this AI reads it
    const float* mTerritoryArea_s;
    // static_param at offset 0x40
    const float* mCatchArea_s;
    // static_param at offset 0x48
    const float* mWaitTimer_s;
    // static_param at offset 0x50
    const sead::Vector3f* mTgtOffset_s;
    /* 0x58 */ ksys::act::BaseProcLink mPartLink;
    /* 0x68 */ MessageReceiverTargetNotice mTargetNotice;
    /// Zero-initialized by the constructor and never read or written anywhere in the binary;
    /// kept only to preserve the original layout.
    /* 0xb0 */ u32 _b0{};
    /* 0xb8 */ uking::action::MessageSenderRepairParts mRepairPartsSender;
    /// Counts down the WaitTimer parameter after a repair message was sent; while it is still
    /// running, notice messages are deferred and the linked actor is not caught again.
    /* 0xe8 */ ksys::Timer mTimer;
    /// Whether the part's main rigid body had Havok deactivation enabled before entering the AI;
    /// used to restore the flag when leaving.
    /* 0xf4 */ bool mDeactivationWasEnabled{true};
    /// Whether the actor is a giant skeleton bone eye inside Hyrule Castle, which widens the
    /// vertical range tolerated when catching the linked actor.
    /* 0xf5 */ bool mIsInHyruleCastleArea{};
};
KSYS_CHECK_SIZE_NX150(StalPartNormal, 0xf8);

}  // namespace uking::ai
