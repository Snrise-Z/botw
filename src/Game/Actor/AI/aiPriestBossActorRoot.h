#pragma once

#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossActorRoot : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossActorRoot, PriestBoss)
public:
    explicit PriestBossActorRoot(const InitArg& arg);
    ~PriestBossActorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    // The remaining virtuals are not decompiled yet. It keeps the slot layout of the original
    // vtable (slot 0x118) so that virtuals declared by derived classes keep their original slots.
    /// Equips the weapons the boss uses in its normal form. The default implementation does
    /// nothing; the body (0x7100508304) has not been decompiled yet.
    virtual void equipBossWeapons();

protected:
};

}  // namespace uking::ai
