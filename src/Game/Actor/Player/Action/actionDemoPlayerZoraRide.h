#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class DemoPlayerZoraRide : public PlayerAction {
    SEAD_RTTI_OVERRIDE(DemoPlayerZoraRide, PlayerAction)
public:
    explicit DemoPlayerZoraRide(const InitArg& arg);
    ~DemoPlayerZoraRide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Set once the saddle model bind and the "RunZoraRide" animation have been set up.
    bool mIsSetUp = false;  // 0x1d
    /// Binds the player's model to the Zora's "Saddle" bone.
    ksys::act::ModelBindInfo mModelBindInfo;  // 0x20
};
KSYS_CHECK_SIZE_NX150(DemoPlayerZoraRide, 0xc0);

}  // namespace uking::action
