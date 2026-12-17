#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMessageSenderPreyDead.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class PreyDead : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PreyDead, ksys::act::ai::Ai)
public:
    explicit PreyDead(const InitArg& arg);
    ~PreyDead() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the current child is the "stopped" child the AI switches to once the
    /// lying-down child has finished.
    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mSendRadius_s{};
    // static_param at offset 0x40
    const bool* mIsEmitForceEscapeSignal_s{};

    /// Sends the "prey dead" message that makes the other prey in range flee.
    /* 0x48 */ MessageSenderPreyDead mPreyDeadSender;

    /// Counts down the interval between two "prey dead" messages.
    /* 0x90 */ ksys::Timer mTimer;

    /// Position the character controller had when entering the state; restored on leave.
    /* 0x9c */ sead::Vector3f mCharacterPos;
};
KSYS_CHECK_SIZE_NX150(PreyDead, 0xa8);

}  // namespace uking::ai
