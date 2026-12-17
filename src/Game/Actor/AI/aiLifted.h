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
    // Not touched by any decompiled code yet.
    /* 0x40 */ u32 _40{};
    // Not touched by any decompiled code yet.
    /* 0x44 */ bool _44{};
    /// Receives the "lifted" message sent by the actor that picked this actor up.
    /* 0x48 */ MessageReceiverLifted mReceiver;
    // Not touched by any decompiled code yet.
    /* 0x90 */ u32 _90{};
};
KSYS_CHECK_SIZE_NX150(Lifted, 0x98);

}  // namespace uking::ai
