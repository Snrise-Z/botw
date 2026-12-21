#pragma once

#include "Game/Actor/AI/aiGolemRootBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class MiniGolemRoot : public GolemRootBase {
    SEAD_RTTI_OVERRIDE(MiniGolemRoot, GolemRootBase)
public:
    explicit MiniGolemRoot(const InitArg& arg);
    ~MiniGolemRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToReaction() override;
    void changeToNormal() override;
    void changeToHeld() override;
    bool isAttentionReceivableMaybe() override;
    bool isReacting() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x310
    bool* mIsAllowReactionLift_a{};
    // static_param at offset 0x318
    const int* mLiftDeadTime_s{};
    /// Set by changeToHeld and cleared on enter_; while it is set the golem is held upside down:
    /// changeToReaction/changeToNormal select the upside-down children and calc_ kills the actor
    /// once the lift dead time has elapsed.
    // 0x320
    bool mIsHeldUpsideDown{};
    /// Time elapsed since the golem was lifted; counts up at the normal frame rate.
    // 0x324
    ksys::Timer mLiftTimer{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(MiniGolemRoot, 0x330);

}  // namespace uking::ai
