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
    void calc_() override;
    void changeToMove();
    void changeToMoveToStopPoint();
    void changeToMoveByRailType();
    void changeToStop(f32 wait_frame);
    void changeToStopAtCurrentPos();
    bool isRailBezier() const;
    f32 getRailPointProgress() const;
    bool getNearestRailPos(f32* progress, sead::Vector3f* rail_pos,
                           const sead::Vector3f& pos) const;

    /// Copies the position the rail mover currently has into @a out.
    void getRailMovePos(sead::Vector3f* out) const;

    friend void startRailAtPosForward(BezierRailMove* ai, f32 progress);

    /// Empty virtual hook; it is never called by the decompiled code and the two subclasses that
    /// override it in the original binary (MoveAndFreeFallGondola and RemainsFireDroneNormal) have
    /// empty bodies as well, so its purpose is unknown. It is the first virtual declared by the
    /// rail-move AI base classes (KorokRailMove has the same empty hook in the same slot) and is
    /// named setupRailMove after RemainsRoot's rail-setup hook.
    virtual void setupRailMove();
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
