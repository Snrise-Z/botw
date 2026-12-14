#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LastBossDemoWarpMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossDemoWarpMove, ksys::act::ai::Ai)
public:
    explicit LastBossDemoWarpMove(const InitArg& arg);
    ~LastBossDemoWarpMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    /// Changes to the "ワープ消失" (warp disappear) child.
    virtual void changeToWarpDisappear();
    /// Changes to the "ワープ移動" (warp move) child.
    virtual void changeToWarpMove();

protected:
};
KSYS_CHECK_SIZE_NX150(LastBossDemoWarpMove, 0x38);

}  // namespace uking::ai
