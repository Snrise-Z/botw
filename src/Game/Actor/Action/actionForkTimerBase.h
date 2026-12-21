#pragma once

#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkTimerBase : public Fork {
    SEAD_RTTI_OVERRIDE(ForkTimerBase, Fork)
public:
    explicit ForkTimerBase(const InitArg& arg);
    ~ForkTimerBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the timer value the action starts with.
    virtual s32 getInitialTimer();
    /// Returns the multiplier applied to the timer, changed by subclasses to make it run in slow
    /// motion.
    virtual f32 getTimerRate() const;

    // 0x30
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(ForkTimerBase, 0x38);

}  // namespace uking::action
