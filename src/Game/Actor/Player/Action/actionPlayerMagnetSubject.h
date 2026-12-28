#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerMagnetSubject : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerMagnetSubject, PlayerAction)
public:
    explicit PlayerMagnetSubject(const InitArg& arg);

    bool isFailed() const override;
    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mDRCEnergy_s{};
};

}  // namespace uking::action
