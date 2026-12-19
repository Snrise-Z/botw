#pragma once

#include "Game/Actor/AI/aiNPCRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NPCMamonoShopRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(NPCMamonoShopRoot, NPCRoot)
public:
    explicit NPCMamonoShopRoot(const InitArg& arg);
    ~NPCMamonoShopRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;

protected:
    /// Returns whether the player is standing close to the monster shop that is linked to this
    /// NPC, "TwnObj_MamonoShop_A_01". The radius is larger while the NPC is being calculated.
    bool isPlayerNearShop();

    // map_unit_param at offset 0x238
    sead::SafeString mMamonoShopPlacement_m{};
    /// Set while the NPC is hidden because the player approached the shop but the shop itself is
    /// not open yet; calc_ shows the NPC again once the shop is ready.
    /* 0x248 */ bool mIsWaitingForShopOpen = false;
};
KSYS_CHECK_SIZE_NX150(NPCMamonoShopRoot, 0x250);

}  // namespace uking::ai
