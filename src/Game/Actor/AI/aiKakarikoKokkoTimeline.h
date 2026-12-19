#pragma once

#include "Game/Actor/AI/aiAnimalTimelineAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KakarikoKokkoTimeline : public AnimalTimelineAI {
    SEAD_RTTI_OVERRIDE(KakarikoKokkoTimeline, AnimalTimelineAI)
public:
    explicit KakarikoKokkoTimeline(const InitArg& arg);
    ~KakarikoKokkoTimeline() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    const sead::SafeString& getTimelineName() const override;

protected:
    /// Updates the timeline name and the schedule's current node from the force-change flags.
    void updateTimelineName();
    // static_param at offset 0x80
    sead::SafeString mForceChangeChildKeyName_s{};
    // static_param at offset 0x90
    sead::SafeString mStartForceChangeFlagName_s{};
    // static_param at offset 0xa0
    sead::SafeString mEndForceChangeFlagName_s{};
    // map_unit_param at offset 0xb0
    sead::SafeString mCheckGatheredFlagName_m{};
    // 0xc0
    sead::SafeString mTimelineName{};
};
KSYS_CHECK_SIZE_NX150(KakarikoKokkoTimeline, 0xd0);

}  // namespace uking::ai
