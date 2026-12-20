#pragma once

#include "Game/Actor/AI/aiSiteBossSwordApproachRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossSwordRailApproach : public SiteBossSwordApproachRoot {
    SEAD_RTTI_OVERRIDE(SiteBossSwordRailApproach, SiteBossSwordApproachRoot)
public:
    explicit SiteBossSwordRailApproach(const InitArg& arg);
    ~SiteBossSwordRailApproach() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getTargetPos(sead::Vector3f* pos) override;

    // dynamic_param at offset 0xc0
    bool* mIsResetOldMoveIdx_d{};
    /// Index of the rail point the boss moves to, or -1 if no point was picked yet. The index is
    /// kept between entries unless "IsResetOldMoveIdx" is set, so the boss does not pick the same
    /// point twice in a row.
    // 0xc8
    s32 mRailPointIndex{-1};
    /// Whether the rail point for the current approach was already picked.
    // 0xcc
    bool mIsRailPointChosen{};
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordRailApproach, 0xd0);

}  // namespace uking::ai
