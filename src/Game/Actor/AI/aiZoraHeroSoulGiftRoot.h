#pragma once

#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ZoraHeroSoulGiftRoot : public HeroSoulGiftRoot {
    SEAD_RTTI_OVERRIDE(ZoraHeroSoulGiftRoot, HeroSoulGiftRoot)
public:
    explicit ZoraHeroSoulGiftRoot(const InitArg& arg);
    ~ZoraHeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool canActivate() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;

    /// Whether the gift may activate. It is cleared while the pause menu is open and set again
    /// once the activation delay has elapsed or the activation message was received.
    // 0x89
    bool mCanActivate;
    /// Frames left before the gift may activate.
    // 0x8c
    s32 mActivateDelay;
};
KSYS_CHECK_SIZE_NX150(ZoraHeroSoulGiftRoot, 0x90);

}  // namespace uking::ai
