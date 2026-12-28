#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProcLink;
}  // namespace ksys::act

namespace uking::act {
class PriestBossMetaAIUnit;
}

namespace uking::ai {

class PriestBossMeta : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossMeta, ksys::act::ai::Ai)
public:
    explicit PriestBossMeta(const InitArg& arg);
    ~PriestBossMeta() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Acquires the entry actor with the given index into @a accessor.
    bool acquireEntryActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor) const;

    /// Returns the AI tree variable the boss's phases share, or nullptr if it is missing.
    uking::act::PriestBossMetaAIUnit* getPriestBossMetaAIUnit();

protected:
    void calc_() override;

    /// Updates @a link if the entry actor can be acquired, then checks the resulting link.
    bool acquireEntryActorLink(s32 index, ksys::act::BaseProcLink* link) const;

    // aitree_variable at offset 0x38
    int* mMetaAILife_a{};
    // aitree_variable at offset 0x40
    int* mMetaAIMaxLife_a{};
    // aitree_variable at offset 0x48
    void* mPriestBossMetaAIUnit_a{};
};
KSYS_CHECK_SIZE_NX150(PriestBossMeta, 0x50);

}  // namespace uking::ai
