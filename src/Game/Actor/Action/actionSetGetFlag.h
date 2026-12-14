#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSetFlag.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetGetFlag : public SetFlag {
    SEAD_RTTI_OVERRIDE(SetGetFlag, SetFlag)
public:
    explicit SetGetFlag(const InitArg& arg);
    ~SetGetFlag() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    sead::SafeString* getFlagName() override;
    void makeGetFlagName() override;

    // GetFlagName at offset 0x20
    sead::FixedSafeString<128> mGetFlagName;
};
KSYS_CHECK_SIZE_NX150(SetGetFlag, 0xB8);

}  // namespace uking::action
