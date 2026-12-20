#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiPriestBossFormation.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class PriestBossLineFormationFall : public PriestBossFormation {
    SEAD_RTTI_OVERRIDE(PriestBossLineFormationFall, PriestBossFormation)
public:
    explicit PriestBossLineFormationFall(const InitArg& arg);
    ~PriestBossLineFormationFall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void updateFormationPhase(uking::act::PriestBossMetaAIUnit* unit) override;
    void changeToAttack() override;
    void changeToPreAttack() override;
    void changeToWait() override;

protected:
    void calc_() override;

    /// Returns the enemy target position with its height replaced by the height of the actor
    /// that the meta AI unit refers to.
    sead::Vector3f getTargetPosAtMetaUnitActorHeight();

    // static_param at offset 0x80
    const float* mWarpHightOffset_s{};
    /// Offset from the target position that the clones appear at. It points to the unit's own
    /// slot on a ring of nine positions around the target and is re-rolled in calc_ while the
    /// attack child is running.
    /* 0x88 */ sead::Vector3f mFallOffset;
    /// Cleared in the constructor and when the AI is entered; no decompiled code reads it yet.
    /* 0x94 */ bool mFallOffsetSet = false;
};
KSYS_CHECK_SIZE_NX150(PriestBossLineFormationFall, 0x98);

}  // namespace uking::ai
