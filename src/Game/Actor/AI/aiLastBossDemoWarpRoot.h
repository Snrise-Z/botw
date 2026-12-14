#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LastBossDemoWarpRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossDemoWarpRoot, ksys::act::ai::Ai)
public:
    explicit LastBossDemoWarpRoot(const InitArg& arg);
    ~LastBossDemoWarpRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    /// Changes to the "ワープ前" (pre-warp) child.
    virtual void changeToPreWarp();
    /// Changes to the "ワープ" (warp) child.
    virtual void changeToWarp();
    /// Changes to the "ワープ後" (post-warp) child.
    virtual void changeToPostWarp();
    /// Restores the actor's state after the warp.
    virtual void restoreAfterWarp();

protected:
    // static_param at offset 0x38
    const bool* mIsPartsActorTgOn_s{};
};
KSYS_CHECK_SIZE_NX150(LastBossDemoWarpRoot, 0x40);

}  // namespace uking::ai
