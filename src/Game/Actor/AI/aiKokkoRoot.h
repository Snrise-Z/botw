#pragma once

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiPreyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class KokkoRoot : public PreyRoot {
    SEAD_RTTI_OVERRIDE(KokkoRoot, PreyRoot)
public:
    /// Cancels the damage of hits whose attacker is the actor named mAvoidCountActorName.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        sead::FixedSafeString<64> mAvoidCountActorName{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x80);

    explicit KokkoRoot(const InitArg& arg);
    ~KokkoRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateGrabAttClient() override;
    void updateStateTransition() override;
    void onChildFinished() override;
    void changeToInitialState() override;
    void changeToFall() override;

    void changeToAngry();
    void startDemo013Event();

    // static_param at offset 0x208
    const int* mStartSpecialAttackCount_s{};
    // static_param at offset 0x210
    sead::SafeString mAvoidCountActorName_s{};
    /// Number of hits counted towards the Kokko's special attack. The special attack starts once
    /// this reaches mStartSpecialAttackCount_s.
    int mSpecialAttackCount{};  // 0x220
    /// Link to the actor that last damaged the Kokko.
    ksys::act::BaseProcLink mAttackerLink;  // 0x228
    /// Counts down to 0 while the special attack is active.
    ksys::Timer mSpecialAttackTimer;  // 0x238
    DamageCallback mDamageCallback;   // 0x248
    /// Leftover debug switch that logs whether the Kokko and the player are indoors.
    bool mShowIndoorStateDebug{};  // 0x2c8

    friend void startKokkoEvent(KokkoRoot* root, ksys::act::BaseProcLink* link);
};
KSYS_CHECK_SIZE_NX150(KokkoRoot, 0x2d0);

/// Marks the Kokko event as running and makes the Kokko angry.
void startKokkoEvent(KokkoRoot* root, ksys::act::BaseProcLink* link);

}  // namespace uking::ai
