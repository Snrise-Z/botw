#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class PriestBossCloneFastWarp : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PriestBossCloneFastWarp, ksys::act::ai::Action)
public:
    explicit PriestBossCloneFastWarp(const InitArg& arg);
    ~PriestBossCloneFastWarp() override;

    /// Acquires the entry actor with the given index into @a accessor.
    bool acquireEntryActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x20
    void* mPriestBossMetaAIUnit_a{};
};

}  // namespace uking::action
