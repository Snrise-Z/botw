#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerStainWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerStainWait, PlayerAction)
public:
    explicit PlayerStainWait(const InitArg& arg);
    ~PlayerStainWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

private:
    // The material index of the color change that was applied last; -1 when unset.
    s32 mColorChangeMaterialIndex = -1;  // 0x20
    // Sends the color change messages to the player's armor actors.
    ksys::MessageTransceiverTxOnly mMessageTransceiver;  // 0x28
    // The player's matrix when entering; restored on leave.
    sead::Matrix34f mMatrix = sead::Matrix34f::ident;  // 0x78
};
KSYS_CHECK_SIZE_NX150(PlayerStainWait, 0xa8);

}  // namespace uking::action
