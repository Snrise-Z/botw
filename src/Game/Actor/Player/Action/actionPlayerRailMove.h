#pragma once

#include "Game/Actor/Player/Action/actionPlayerGuidedMove.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::action {

class PlayerRailMove : public PlayerGuidedMove {
    SEAD_RTTI_OVERRIDE(PlayerRailMove, PlayerGuidedMove)
public:
    explicit PlayerRailMove(const InitArg& arg);
    ~PlayerRailMove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool getTargetPos(sead::Vector3f* pos) override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    sead::SafeString mRailName_d{};
    ksys::map::RailMover mRailMover;
};
KSYS_CHECK_SIZE_NX150(PlayerRailMove, 0xc8);

}  // namespace uking::action
