#pragma once

#include "Game/Actor/AI/aiRangeSelectAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RangeSelectTwoAction : public RangeSelectAction {
    SEAD_RTTI_OVERRIDE(RangeSelectTwoAction, RangeSelectAction)
public:
    explicit RangeSelectTwoAction(const InitArg& arg);
    ~RangeSelectTwoAction() override;

    void loadParams_() override;

    void selectActionByDistance() override;

    /// @return whether the actor is too far away from the target to attack it.
    virtual bool isFarFromTarget() const;

protected:
    // static_param at offset 0x58
    const float* mFarDist_s{};
    // static_param at offset 0x60
    const float* mBaseDist_s{};
    // Cleared by the constructor, but no code in the binary ever sets or reads it.
    /* 0x68 */ u8 _68[8]{};
};
KSYS_CHECK_SIZE_NX150(RangeSelectTwoAction, 0x70);

}  // namespace uking::ai
