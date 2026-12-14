#pragma once

#include "Game/Actor/Action/actionSimpleLineBeam.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class GuardianMiniLineBeam : public SimpleLineBeam {
    SEAD_RTTI_OVERRIDE(GuardianMiniLineBeam, SimpleLineBeam)
public:
    explicit GuardianMiniLineBeam(const InitArg& arg);
    ~GuardianMiniLineBeam() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    void setBeamAttackParams() override;

    /// Sends a message to the beam's source actor when the beam has hit the player.
    void notifyBeamHitPlayer();
    /// Sends a message to the ice maker block the beam is stuck in once the timer has elapsed.
    void sendMessageToIceMakerBlockAfterTimer();

    // static_param at offset 0x50
    const int* mIceBlockBreakTime_s{};
    // 0x58
    ksys::act::BaseProcLink mIceMakerBlockLink;
    // 0x68
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};
KSYS_CHECK_SIZE_NX150(GuardianMiniLineBeam, 0x78);

}  // namespace uking::action
