#pragma once

#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/TravelerRoute.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(AssassinRoot, NPCRoot)
public:
    explicit AssassinRoot(const InitArg& arg);
    ~AssassinRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;

    /// Hook that the original declares but no decompiled code calls yet.
    virtual void onDefaultStateChange() {}

protected:
    // static_param at offset 0x238
    const float* mChangeDistance_s{};
    // map_unit_param at offset 0x240
    sead::SafeString mEquipItem1_m{};
    // map_unit_param at offset 0x250
    sead::SafeString mEquipItem2_m{};
    // map_unit_param at offset 0x260
    sead::SafeString mEquipItem3_m{};
    // map_unit_param at offset 0x270
    sead::SafeString mEquipItem4_m{};
    // map_unit_param at offset 0x280
    sead::SafeString mRideHorseName_m{};
    // The route this actor travels along. The actor keeps a pointer to it while the AI is active.
    /* 0x290 */ TravelerRoute mTravelerRoute;
};
KSYS_CHECK_SIZE_NX150(AssassinRoot, 0xa48);

}  // namespace uking::ai
