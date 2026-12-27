#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

class ControlRailRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ControlRailRoot, ksys::act::ai::Ai)
public:
    explicit ControlRailRoot(const InitArg& arg);
    ~ControlRailRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool skip_enter) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual f32 getRailMoveSpeed() = 0;
    virtual ksys::map::Rail* getRail();
    virtual void advanceRailPos();
    virtual void startRailMove();
    virtual void onReachRailPoint();
    virtual bool shouldTurnBackAtRailEnd();

    void startRailAtPosForward(ksys::map::Rail* rail, f32 progress);
    void setRailByNameOrNearestJunction(const sead::SafeString& name, const sead::Vector2f& range,
                                        f32 progress);
    bool isAtRailEndWithoutJunction(f32 margin) const;
    bool switchToJunctionRailAtEnd(f32 progress);
    bool switchToJunctionRailAtStart(f32 progress);
    bool setRailPosition(f32 progress);
    bool findNearestRailPosition(f32* progress, sead::Vector3f* rail_pos,
                                 const sead::Vector3f& pos) const;
    void changeToMove();
    void changeToMoveToStopPoint();
    void changeToStop(f32 wait_frame);
    void changeToStopAndFail();
    sead::Vector3f calcFrontDir() const;

    /// A control rail follows the first junction rather than choosing a route by direction.
    /// Both placement searches select connectable rails. Actor-linked rails must likewise
    /// provide RailConnectablePoint endpoints before a junction can be followed.
    class ControlRailMover : public ksys::map::RailMover {
    public:
        const ksys::map::RailConnectablePoint* getPoint(s32 index) const;
        const ksys::map::RailConnectablePoint* getLastPoint() const;
    };
    ControlRailMover mRailMover;
};
KSYS_CHECK_SIZE_NX150(ControlRailRoot, 0x98);

}  // namespace uking::ai
