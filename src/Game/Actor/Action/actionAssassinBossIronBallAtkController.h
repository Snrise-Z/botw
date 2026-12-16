#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionTurnToTargetASController.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The turn-to-target controller that AssassinBossIronBallAtkWithRot embeds. In addition to the
/// behaviour that TurnToTargetASController already provides, it keeps the target position that
/// the owning action computed (see AssassinBossIronBallAtkWithRot::calc_).
/// The original name of this class is not known; its layout is known from the constructors at
/// 0x71002a6b28 (base class) and 0x71002a68b0 (this class).
class AssassinBossIronBallAtkController : public TurnToTargetASController {
    SEAD_RTTI_OVERRIDE(AssassinBossIronBallAtkController, TurnToTargetASController)
public:
    explicit AssassinBossIronBallAtkController(ksys::act::ai::ActionBase* owner);
    ~AssassinBossIronBallAtkController() override = default;

    void getTargetPos(sead::Vector3f* out) override;

    /// The position that getTargetPos hands back; set by the owning action in calc_.
    // 0x5c
    sead::Vector3f mTargetPos{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossIronBallAtkController, 0x68);

}  // namespace uking::action
