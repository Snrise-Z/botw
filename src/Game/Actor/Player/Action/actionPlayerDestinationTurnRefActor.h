#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerDestinationTurnRefActor : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDestinationTurnRefActor, PlayerAction)
public:
    explicit PlayerDestinationTurnRefActor(const InitArg& arg);
    ~PlayerDestinationTurnRefActor() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;
    virtual void updateAnimation();
    virtual bool isAnimFinished() const;
    virtual bool usesPartBind() const;

protected:
    void calc_() override;

private:
    void resolveRefActorLink();
    void getRefActorMtx(sead::Matrix34f* mtx);

    // dynamic_param at offset 0x20
    sead::SafeString mUniqName_d{};
    // The yaw the player should turn to; computed from the referenced actor's position.
    s32 mDestinationYaw = 0;  // 0x30
    // The player's proc link, used to look up the referenced actor's placement links.
    ksys::act::BaseProcLink mProcLink;  // 0x38
    // The referenced actor, once it has been resolved.
    ksys::act::BaseProcLink mRefActorLink;  // 0x48
    // The index of the resolved placement reference in the player's link data.
    s32 mRefActorIndex = 0;  // 0x58
};
KSYS_CHECK_SIZE_NX150(PlayerDestinationTurnRefActor, 0x60);

}  // namespace uking::action
