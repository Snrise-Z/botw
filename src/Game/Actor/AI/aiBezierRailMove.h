#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

class BezierRailMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BezierRailMove, ksys::act::ai::Ai)
public:
    explicit BezierRailMove(const InitArg& arg);
    ~BezierRailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToNextRailMove();

protected:
    friend void startRailAtPosForward(BezierRailMove* ai, f32 progress);

    /// Unknown virtual hook; some subclasses override it.
    virtual void m34() {}
    /// Returns the speed along the rail; every concrete rail-move subclass provides it.
    virtual f32 calcRailMoveSpeed();
    /// Returns the rail that the mover follows, or nullptr if there is none.
    virtual ksys::map::Rail* getRail();
    /// Advances the position along the rail.
    virtual void advanceRailPos();
    /// Starts moving along the rail.
    virtual void startRailMove();
    virtual void onReachRailPoint();
    /// Returns whether the mover should turn back once it reaches the end of the rail.
    virtual bool shouldTurnBackAtRailEnd();

    // static_param at offset 0x38
    const bool* mIsIgnoreNoWaitStopPoint_s{};
    // 0x40
    ksys::map::RailMover mRailMover{};
};
KSYS_CHECK_SIZE_NX150(BezierRailMove, 0xa0);

}  // namespace uking::ai
