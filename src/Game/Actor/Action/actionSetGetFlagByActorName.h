#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSetFlag.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetGetFlagByActorName : public SetFlag {
    SEAD_RTTI_OVERRIDE(SetGetFlagByActorName, SetFlag)
public:
    explicit SetGetFlagByActorName(const InitArg& arg);
    ~SetGetFlagByActorName() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

    sead::SafeString* getFlagName() override;
    void makeGetFlagName() override;

protected:
    // dynamic_param at offset 0x20
    sead::SafeString mActorName_d{};

    // GetFlagName at offset 0x30
    sead::FixedSafeString<128> mGetFlagName;
};
KSYS_CHECK_SIZE_NX150(SetGetFlagByActorName, 0xC8);

}  // namespace uking::action
