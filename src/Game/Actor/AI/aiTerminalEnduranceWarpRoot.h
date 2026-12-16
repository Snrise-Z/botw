#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class TerminalEnduranceWarpRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TerminalEnduranceWarpRoot, ksys::act::ai::Ai)
public:
    explicit TerminalEnduranceWarpRoot(const InitArg& arg);
    ~TerminalEnduranceWarpRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /* 0x38 */ uking::act::AttentionBinder mAttentionBinder;
};
KSYS_CHECK_SIZE_NX150(TerminalEnduranceWarpRoot, 0x78);

}  // namespace uking::ai
