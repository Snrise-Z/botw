#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

class KorokRailMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KorokRailMove, ksys::act::ai::Ai)
public:
    explicit KorokRailMove(const InitArg& arg);
    ~KorokRailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToMove();
    void changeToMoveToStopPoint();
    void changeToStop(f32 wait_frame);
    void changeToStopChild();
    void changeToGoToRail(const sead::Vector3f& pos);
    void changeToNextRailMove();
    bool isRailBezier() const;
    f32 getCurrentRailPointWaitFrame() const;
    void addMoveSpeed(ksys::act::ai::InlineParamPack* params) const;
    void addRailType(ksys::act::ai::InlineParamPack* params) const;

    /// Empty virtual hook shared with the other rail-move AIs; it is never called by the
    /// decompiled code and its body is empty (same slot as BezierRailMove::setupRailMove).
    virtual void setupRailMove();
    /// Returns the speed the mover travels along the rail with.
    virtual f32 calcRailMoveSpeed();
    /// Returns the rail the mover follows.
    virtual ksys::map::Rail* getRail();
    /// Advances the position along the rail.
    virtual void advanceRailPos();
    /// The invisible Korok overrides this to ignore the vertical component.
    virtual void calcOffsetFromPos(sead::Vector3f* offset, sead::Vector3f* pos);
    /// Recomputes the current rail progress from the actor's position.
    virtual void resetRailPos();
    virtual void onReachRailPoint();
    /// Returns whether the mover should turn back once it reaches the end of the rail.
    virtual bool shouldTurnBackAtRailEnd();

    // static_param at offset 0x38
    const float* mOnRailDistance_s{};
    // static_param at offset 0x40
    const float* mFarDistance_s{};
    // static_param at offset 0x48
    const bool* mIsIgnoreNoWaitStopPoint_s{};
    // map_unit_param at offset 0x50
    const float* mRailMoveSpeed_m{};
    // 0x58
    ksys::map::RailMover mRailMover{};
    // 0xb8
    s32 mRailPointIdx = 0;
};
KSYS_CHECK_SIZE_NX150(KorokRailMove, 0xc0);

}  // namespace uking::ai
