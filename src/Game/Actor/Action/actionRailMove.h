#pragma once

#include "Game/Actor/Action/actionDestPointMoveBase.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::action {

class RailMove : public DestPointMoveBase {
    SEAD_RTTI_OVERRIDE(RailMove, DestPointMoveBase)
public:
    explicit RailMove(const InitArg& arg);
    ~RailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateMoveDir() override;

    sead::SafeString mRailName_d{};
    ksys::map::RailMover mRailMover;
};
KSYS_CHECK_SIZE_NX150(RailMove, 0xc8);

}  // namespace uking::action
