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

    /// Number of frames the root waits before the hero soul may be activated.
    static constexpr s32 cActivateDelay = 0x1e;

    // 0x89 whether the gift may activate
    bool mCanActivate;
    // 0x8c frames left before the hero soul may be activated
    s32 mCountdown;
};
KSYS_CHECK_SIZE_NX150(ZoraHeroSoulGiftRoot, 0x90);

}  // namespace uking::ai
