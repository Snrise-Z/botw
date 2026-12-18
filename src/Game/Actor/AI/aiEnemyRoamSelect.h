#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EnemyRoamSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyRoamSelect, ksys::act::ai::Ai)
public:
    explicit EnemyRoamSelect(const InitArg& arg);
    ~EnemyRoamSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the enemy is away from its roam center and should not return to it yet.
    bool isNotReturn() const;
    /// Returns whether the timer that delays the next view actor lookup is still counting down.
    bool isRelinkTimerRunning() const { return !(mRelinkTimer <= 0.0f); }

    // static_param at offset 0x38
    const float* mHideGrassHeight_s{};
    // static_param at offset 0x40
    const float* mNotReturnDist_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mCentralPos_d{};

    /// Link to the actor that the enemy's view AI follows.
    // 0x50
    ksys::act::BaseProcLink mViewActorLink;
    /// The actor the enemy's view AI was following the last time it was told to change.
    // 0x60
    ksys::act::BaseProcLink mPrevViewActorLink;

    /// Time left before the view actor is looked up again.
    // 0x70
    f32 mRelinkTimer{};
    /// Reaction that the linked view actor was last seen showing (a higher value means a more
    /// noticeable reaction); -1 when the link is gone.
    // 0x74
    s32 mViewActorReaction{-1};
    /// Whether the enemy's view AI is currently following a linked actor.
    // 0x78
    bool mViewActorLinked{};
};
KSYS_CHECK_SIZE_NX150(EnemyRoamSelect, 0x80);

/// Looks for an actor linked to the enemy that the view AI can follow and stores it in the AI's
/// view actor link.
/// The body (0x71003b384c) has not been decompiled yet; only its signature is known.
bool findLinkedEnemyViewActor(EnemyRoamSelect* ai);

}  // namespace uking::ai
