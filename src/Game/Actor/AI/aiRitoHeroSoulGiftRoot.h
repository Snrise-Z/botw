#pragma once

#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class RitoHeroSoulGiftRoot : public HeroSoulGiftRoot {
    SEAD_RTTI_OVERRIDE(RitoHeroSoulGiftRoot, HeroSoulGiftRoot)
public:
    explicit RitoHeroSoulGiftRoot(const InitArg& arg);
    ~RitoHeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void changeToExit() override;
    bool canActivate() override;

protected:
    void setPosition();

    // static_param at offset 0x90
    sead::SafeString mActorName_s{};
    // static_param at offset 0xa0
    const sead::Vector3f* mScale_s{};
    // 0xa8
    ksys::act::BaseProcLink mBaseProcLink;
    // 0xb8
    bool mPositionSet = false;
};

}  // namespace uking::ai
