#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TurnForLookingAround : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TurnForLookingAround, ksys::act::ai::Ai)
public:
    explicit TurnForLookingAround(const InitArg& arg);
    ~TurnForLookingAround() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// The turn phases the action goes through while looking around, in order:
    /// look towards the +Angle side, back to the actor's forward direction, look towards the
    /// -Angle side and finally forward again.
    enum class State : s32 {
        Init = 0,
        TurnedToRotatedPos = 1,
        TurnedToForwardPos = 2,
        TurnedToNegatedRotatedPos = 3,
        TurnedToForwardPosAgain = 4,
    };

    void changeToTurnChildAtRotatedPos();
    void changeToTurnChildAtForwardPos();
    void changeToTurnChildAtNegatedRotatedPos();
    void changeToTurnChildAtForwardPosAgain();

    // static_param at offset 0x38
    const float* mAngle_s{};
    // 0x40
    State mState{};
    // 0x44
    sead::Vector3f mDir;
};
KSYS_CHECK_SIZE_NX150(TurnForLookingAround, 0x50);

}  // namespace uking::ai
