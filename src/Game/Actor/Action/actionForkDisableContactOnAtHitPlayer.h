#pragma once

#include "Game/Actor/Action/actionForkDisableContact.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkDisableContactOnAtHitPlayer : public ForkDisableContact {
    SEAD_RTTI_OVERRIDE(ForkDisableContactOnAtHitPlayer, ForkDisableContact)
public:
    explicit ForkDisableContactOnAtHitPlayer(const InitArg& arg);
    ~ForkDisableContactOnAtHitPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool shouldEnableContacts() const override;
    bool shouldKeepContactsEnabled() const override;

protected:
    void calc_() override;
};

}  // namespace uking::action
