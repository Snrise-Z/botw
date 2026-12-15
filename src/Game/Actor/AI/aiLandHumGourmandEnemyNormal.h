#pragma once

#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LandHumGourmandEnemyNormal : public LandHumEnemyNormal {
    SEAD_RTTI_OVERRIDE(LandHumGourmandEnemyNormal, LandHumEnemyNormal)
public:
    explicit LandHumGourmandEnemyNormal(const InitArg& arg);
    ~LandHumGourmandEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Matches the awareness source of a specific actor, identified by its BaseProc id.
    class AwarenessFilter : public ksys::act::AwarenessFilter {
    public:
        explicit AwarenessFilter(u32 base_proc_id) : mBaseProcId(base_proc_id) {}

        bool isMatch(ksys::act::AwarenessSource* source) override;

    private:
        /* 0x28 */ u32 mBaseProcId;
    };
    KSYS_CHECK_SIZE_NX150(AwarenessFilter, 0x30);
    // static_param at offset 0x400
    const int* mRefindBaitTime_s{};
    // static_param at offset 0x408
    const int* mEatArea_s{};
    // static_param at offset 0x410
    const int* mEatNavType_s{};
    // aitree_variable at offset 0x430
    void* mTargetBaitActorLink_a{};
    // aitree_variable at offset 0x438
    bool* mIsTrgChangeUnderWaterState_a{};
};

}  // namespace uking::ai
