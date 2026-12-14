#pragma once

#include "Game/Actor/Action/actionForkDisableContact.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkDisableContactByPreAS : public ForkDisableContact {
    SEAD_RTTI_OVERRIDE(ForkDisableContactByPreAS, ForkDisableContact)
public:
    explicit ForkDisableContactByPreAS(const InitArg& arg);
    ~ForkDisableContactByPreAS() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool shouldEnableContacts() const override;
    bool shouldKeepContactsEnabled() const override;

protected:
    void calc_() override;

    // static_param at offset 0xd8
    const int* mDisableTime_s{};
    sead::SafeString mPreASName[5];  // 0xe0
    ksys::Timer mTimer;              // 0x130
    bool mShouldEnableContacts{};    // 0x13c
};
KSYS_CHECK_SIZE_NX150(ForkDisableContactByPreAS, 0x140);

}  // namespace uking::action
