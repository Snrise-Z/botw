#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class RailMoveRemains : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveRemains, ksys::act::ai::Ai)
public:
    explicit RailMoveRemains(const InitArg& arg);
    ~RailMoveRemains() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void leave_() override;
    void loadParams_() override;
    void applyParams() override;

    virtual ksys::map::Rail* getRail();
    virtual void changeToPause();
    virtual void changeToStop();
    virtual void changeToMove();
    virtual void changeToReactivate();
    virtual bool shouldPause();
    virtual bool shouldResume();
    virtual f32 getSpeedScale();
    virtual f32 getInitPosByRailRatio();
    virtual f32 getMoveSpeed();
    virtual void updateRailMove();
    virtual ksys::map::RailMover* getRailMover();
    virtual void setActorTransform(const sead::Vector3f& pos, const sead::Vector3f& front_dir);
    virtual void getCurrentRailPos(sead::Vector3f* pos);

protected:
    void calc_() override;
    bool calcRailPosAndDir(const ksys::map::Rail* rail, f32 progress, sead::Vector3f* pos,
                           sead::Vector3f* front_dir) const;

    const float* mReactivateTime_s{};
    const float* mFrontCheckMinDist_s{};
    const float* mFrontDirUpdateInterval_s{};
    const float* mSpeedScale_s{};
    const float* mInitPosByRailRatio_s{};
    ksys::map::RailMover* mRailMover{};
    sead::Vector3f mFrontDir{};
    ksys::Timer mFrontDirUpdateTimer;
};
KSYS_CHECK_SIZE_NX150(RailMoveRemains, 0x80);

}  // namespace uking::ai
