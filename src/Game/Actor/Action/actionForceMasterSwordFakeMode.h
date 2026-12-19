#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForceMasterSwordFakeMode : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForceMasterSwordFakeMode, ksys::act::ai::Action)
public:
    explicit ForceMasterSwordFakeMode(const InitArg& arg);
    ~ForceMasterSwordFakeMode() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
};

KSYS_CHECK_SIZE_NX150(ForceMasterSwordFakeMode, 0x20);

}  // namespace uking::action
