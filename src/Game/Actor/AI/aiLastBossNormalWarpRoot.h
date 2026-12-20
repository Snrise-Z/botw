#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LastBossNormalWarpRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossNormalWarpRoot, ksys::act::ai::Ai)
public:
    explicit LastBossNormalWarpRoot(const InitArg& arg);
    ~LastBossNormalWarpRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Changes to the "ワープ前行動" (pre-warp) child.
    virtual void changeToPreWarpAction();
    /// Adds the warp parameters to the pack passed to a warp child.
    virtual void addWarpParams(ksys::act::ai::InlineParamPack* pack);
    /// Changes to the "ワープ" (warp) child.
    virtual void changeToWarp();
    /// Changes to the "ワープ後行動" (post-warp) child.
    virtual void changeToPostWarpAction();
    /// Restores the actor's state after the warp.
    virtual void restoreAfterWarp();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const bool* mIsKeepDisableDraw_s{};
    // static_param at offset 0x40
    sead::SafeString mSleepPartsActorName_s{};
    // dynamic_param at offset 0x50
    bool* mIsReturnHome_d{};
    // dynamic_param at offset 0x58
    bool* mIsForceWarp_d{};
    // dynamic_param at offset 0x60
    bool* mIsPartsActorTgOn_d{};
    // dynamic_param at offset 0x68
    bool* mIsPartsWarpEffectSync_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78 (unused: the constructor only zero-initialises it; no function in the binary reads it)
    bool _78 = false;
};
KSYS_CHECK_SIZE_NX150(LastBossNormalWarpRoot, 0x80);

}  // namespace uking::ai
