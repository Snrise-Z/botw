#pragma once

#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiMessageSenderGerudoHeroSoulGift.h"
#include "Game/Actor/Action/actionMessageSenderLightningStun.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GerudoHeroSoulGiftRoot : public HeroSoulGiftRoot {
    SEAD_RTTI_OVERRIDE(GerudoHeroSoulGiftRoot, HeroSoulGiftRoot)
public:
    explicit GerudoHeroSoulGiftRoot(const InitArg& arg);
    ~GerudoHeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool canActivate() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;

    /// Tells the actors that are close enough that a hero soul has been gifted, stuns them with a
    /// lightning stun and notifies the last boss, then disables this actor's awareness.
    void notifyAndDisableNearbyAwareness();

    /// Number of frames the root waits before the hero soul may be activated.
    static constexpr s32 cActivateDelay = 10;

    // static_param at offset 0x90
    const float* mMaxLength_s{};
    // 0x98 frames left before the hero soul may be activated
    s32 mCountdown = cActivateDelay;
    // 0x9c set once the player has announced the attack while the root was waiting
    bool mCanActivate = false;
    // 0x9d set once the AS trigger event of the attack has fired
    bool mTriggered = false;
    // 0xa0
    MessageSenderGerudoHeroSoulGift mGiftSender;
    // 0xb8
    action::MessageSenderLightningStun mStunSender;
};
KSYS_CHECK_SIZE_NX150(GerudoHeroSoulGiftRoot, 0xe8);

}  // namespace uking::ai
