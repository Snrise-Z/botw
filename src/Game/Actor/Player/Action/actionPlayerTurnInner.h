#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class PlayerTurnInner : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerTurnInner, PlayerAction)
public:
    explicit PlayerTurnInner(const InitArg& arg);
    ~PlayerTurnInner() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;
    virtual void initTurnTarget();
    virtual void startTurn();
    virtual void updateTurn(ksys::phys::CharacterController* cc);

    sead::Vector3f mTargetDir = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(PlayerTurnInner, 0x30);

}  // namespace uking::action
