#pragma once

#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

class ForkSwapPartsItemFromDropTable : public Fork {
    SEAD_RTTI_OVERRIDE(ForkSwapPartsItemFromDropTable, Fork)
public:
    explicit ForkSwapPartsItemFromDropTable(const InitArg& arg);
    ~ForkSwapPartsItemFromDropTable() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x30
    sead::SafeString mPartsKey_s[5]{};

    // handles for the actors that are being created
    ksys::act::BaseProcHandle mHandles[5];  // 0x80
};
KSYS_CHECK_SIZE_NX150(ForkSwapPartsItemFromDropTable, 0xd0);

}  // namespace uking::action
