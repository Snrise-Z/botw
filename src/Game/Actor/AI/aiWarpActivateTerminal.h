#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class WarpActivateTerminal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WarpActivateTerminal, ksys::act::ai::Ai)
public:
    explicit WarpActivateTerminal(const InitArg& arg);
    ~WarpActivateTerminal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Returns whether the terminal's attention is blocked because the remains it belongs to is
    /// currently being rotated as part of a dungeon puzzle.
    bool isBlockedByRemainsRotation();

    // static_param at offset 0x38
    const float* mDoLimitAngle_s{};
    // static_param at offset 0x40
    const bool* mIsAbleToReboot_s{};
    // static_param at offset 0x48
    const bool* mIsCheckLimit_s{};
    // static_param at offset 0x50
    const bool* mIsRejectMsgForRemains_s{};
    // map_unit_param at offset 0x58
    const int* mRemainsTerminalType_m{};
    // map_unit_param at offset 0x60
    const int* mRemainsTerminalIndex_m{};

    /* 0x68 */ uking::act::AttentionBinder mAttentionBinder;
    /// Set while the terminal should boot even though no attention message was received.
    /* 0xa8 */ bool mIsBootRequested{};
};
KSYS_CHECK_SIZE_NX150(WarpActivateTerminal, 0xb0);

}  // namespace uking::ai
