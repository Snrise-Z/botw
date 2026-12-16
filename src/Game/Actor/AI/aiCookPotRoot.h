#pragma once

#include "Game/Actor/Action/actionMessageSenderPlayerAreaInOut.h"
#include "Game/Actor/actCurrentCookResultHolder.h"
#include "Game/Cooking/cookManager.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

/// Root AI of cooking pots. It tracks whether the pot is burning, cooks the items the player put
/// in the pot, plays the cooking demo and tells the area system when a player stands next to the
/// lit pot.
class CookPotRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CookPotRoot, ksys::act::ai::Ai)
public:
    explicit CookPotRoot(const InitArg& arg);
    ~CookPotRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void calc_() override;

    /// Tells the area system whether a player is standing next to the pot while the pot is lit.
    void updatePlayerNearIgnitedStateMaybe();

protected:
    // map_unit_param at offset 0x38
    const bool* mInitBurnState_m{};
    // aitree_variable at offset 0x40
    void* mCurrentCookResultHolder_a{};
    /// Set once the player put ingredients in the pot; cleared again if cooking failed.
    bool mIsCooking{true};  // 0x48
    /// Set once the cooking demo has been played for the current cook.
    bool mHasFinishedCookItem{true};  // 0x49
    /// Ingredient data that was handed to the cooking manager.
    CookArg mCookArg;  // 0x50
    /// Names of the ingredients that were taken out of the player's carried box.
    sead::Buffer<sead::FixedSafeString<64>> mCookIngredients;  // 0x230
    /// Cached result of Actor::checkBasicSig.
    bool mBasicSigOn{};  // 0x240
    /// Cached result of Actor::hasPlacementLinkForBasicSig.
    bool mHasPlacementLinkForBasicSig{};  // 0x241
    /// Whether the player is near the pot; mirrors the payload of mAreaSender.
    bool mIsPlayerNear{};  // 0x242
    /// Reports to the area system whether a player is inside the pot's area of interest.
    action::MessageSenderPlayerAreaInOut mAreaSender;  // 0x248
    /// Holds the result of the most recent cook; installed in the AI tree variable on enter.
    CurrentCookResultHolder mCookResultHolder;  // 0x288
};
KSYS_CHECK_SIZE_NX150(CookPotRoot, 0x4B8);

}  // namespace uking::ai
