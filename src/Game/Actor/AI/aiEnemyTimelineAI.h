#pragma once

#include "Game/Actor/AI/aiTimelineAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyTimelineAI : public TimelineAI {
    SEAD_RTTI_OVERRIDE(EnemyTimelineAI, TimelineAI)
public:
    explicit EnemyTimelineAI(const InitArg& arg);
    ~EnemyTimelineAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    const sead::SafeString& getTimelineName() const override;
    bool canPlayTimeline(const sead::SafeString& name) const override;
    void addTimelineParams(const sead::SafeString& name,
                           ksys::act::ai::InlineParamPack* params) const override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    // dynamic_param at offset 0x40
    sead::Vector3f* mCentralPos_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyTimelineAI, 0x48);

}  // namespace uking::ai
