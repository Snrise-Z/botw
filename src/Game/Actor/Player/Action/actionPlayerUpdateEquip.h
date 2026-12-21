#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class PlayerUpdateEquip : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerUpdateEquip, PlayerAction)
public:
    explicit PlayerUpdateEquip(const InitArg& arg);
    ~PlayerUpdateEquip() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Bind information for the equipment models this action attaches to the player.
    ksys::act::ModelBindInfo mModelBindInfo;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerUpdateEquip, 0xc0);

}  // namespace uking::action
