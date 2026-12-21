#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::ai {

class PlayerZoraRide : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerZoraRide, ksys::act::ai::Ai)
public:
    explicit PlayerZoraRide(const InitArg& arg);
    ~PlayerZoraRide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Updates the player's equipment while the player is riding the Zora.
    /// @return whether the equipment change was handled.
    bool updateEquipmentChange();

    /// Binds the player's model to the Zora's "Saddle" bone while riding.
    ksys::act::ModelBindInfo mModelBindInfo;  // 0x38
    /// Set once the bind info has been applied to the actor.
    bool mIsModelBound = false;  // 0xd8
    /// Set by enter_. The first calc_ that gets past the child handling clears it and returns, so
    /// that the AI is not failed before the connected calc parent requested in enter_ exists.
    bool mWaitingForCalcParent = false;  // 0xd9
};
KSYS_CHECK_SIZE_NX150(PlayerZoraRide, 0xe0);

}  // namespace uking::ai
