#pragma once

#include "Game/Actor/AI/aiMessageReceiverLifted.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class Lifted : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(Lifted, ksys::act::ai::Ai)
public:
    explicit Lifted(const InitArg& arg);
    ~Lifted() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const bool* mIsGetItem_s{};
    // Not modelled yet: a 4-byte value at 0x40 and a bool at 0x44.
    u8 _40[0x8];
    /// Receives the "lifted" message sent by the actor that picked this actor up.
    /* 0x48 */ MessageReceiverLifted mReceiver;
    // Not modelled yet: a bool at 0x90.
    u8 _90[0x8];
};
KSYS_CHECK_SIZE_NX150(Lifted, 0x98);

}  // namespace uking::ai
