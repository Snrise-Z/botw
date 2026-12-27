#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerWakeBoard : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerWakeBoard, PlayerAction)
public:
    explicit PlayerWakeBoard(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    bool mDismountRequested = false;
};
KSYS_CHECK_SIZE_NX150(PlayerWakeBoard, 0x20);

}  // namespace uking::action
