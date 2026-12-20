#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerStainCarryWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerStainCarryWait, PlayerAction)
public:
    explicit PlayerStainCarryWait(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool isChangeable() const override;

protected:
    void calc_() override;

private:
    /// Set when the carry box reports that the player grabbed an item; calc_ then plays the
    /// grab animation on the face and clears the flag again.
    bool mReceivedGrabPouchMessage = false;  // 0x1d
};
KSYS_CHECK_SIZE_NX150(PlayerStainCarryWait, 0x20);

}  // namespace uking::action
