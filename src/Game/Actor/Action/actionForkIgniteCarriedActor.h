#pragma once

#include "Game/Actor/Action/actionConnectIgniteActorASController.h"
#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkIgniteCarriedActor : public Fork {
    SEAD_RTTI_OVERRIDE(ForkIgniteCarriedActor, Fork)
public:
    explicit ForkIgniteCarriedActor(const InitArg& arg);
    ~ForkIgniteCarriedActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    ConnectIgniteActorASController mController;
};
KSYS_CHECK_SIZE_NX150(ForkIgniteCarriedActor, 0x70);

}  // namespace uking::action
