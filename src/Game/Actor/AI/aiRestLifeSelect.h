#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RestLifeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RestLifeSelect, ksys::act::ai::Ai)
public:
    explicit RestLifeSelect(const InitArg& arg);
    ~RestLifeSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToHealthyOrNearDeath(ksys::act::ai::InlineParamPack* params);

    /// Returns the actor's current life, or 1 when it has no life pointer.
    s32 getLifeValue() const;
    /// Returns whether the given life value is below the configured life ratio.
    bool isNearDeath(f32 life) const;

    // static_param at offset 0x38
    const float* mLifeRatio_s{};
    // static_param at offset 0x40
    const bool* mIsTrgOnly_s{};
    // static_param at offset 0x48
    const bool* mIsEnter_s{};
    // 0x50
    s32 mPrevLife{};
    // Set when the actor's life drops below the configured ratio, cleared on enter.
    // 0x54
    bool mIsTriggered{};
};
KSYS_CHECK_SIZE_NX150(RestLifeSelect, 0x58);

}  // namespace uking::ai
