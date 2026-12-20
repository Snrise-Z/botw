#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwarmRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(SwarmRoot, EnemyRoot)
public:
    explicit SwarmRoot(const InitArg& arg);
    ~SwarmRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    bool shouldChangeToReaction() override;

protected:
    // static_param at offset 0x1d8
    sead::SafeString mASName_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmRoot, 0x1e8);

}  // namespace uking::ai
