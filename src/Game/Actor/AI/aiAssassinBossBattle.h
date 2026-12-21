#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinBossBattle, ksys::act::ai::Ai)
public:
    explicit AssassinBossBattle(const InitArg& arg);
    ~AssassinBossBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Writes to @a pos the point at the configured battle distance from the anchor object
    /// towards this actor. The second battle distance is used unless the actor's life is below
    /// the dying life ratio.
    void calcTargetPos(sead::Vector3f* pos) const;

    // static_param at offset 0x38
    const int* mRetFrmDmgAtkTimer_s{};
    // static_param at offset 0x40
    const float* mIntervalIntensity_s{};
    // static_param at offset 0x48
    const float* mHomeDist_s{};
    // static_param at offset 0x50
    const float* mBattleDist_s{};
    // static_param at offset 0x58
    const float* mDyingLifeRatio_s{};
    // static_param at offset 0x60
    const float* mBattleDistSecond_s{};
    // static_param at offset 0x68
    const float* mReturnHeight_s{};
    // static_param at offset 0x70
    sead::SafeString mAnchorName_s{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossBattle, 0x80);

}  // namespace uking::ai
