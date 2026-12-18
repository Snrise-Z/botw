#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class GetItemNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GetItemNormal, ksys::act::ai::Ai)
public:
    explicit GetItemNormal(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the player is touching the item, so the get demo can be started.
    virtual bool shouldGetItem();
    /// Returns whether the item actor should be kept after the get demo instead of being deleted.
    virtual bool shouldKeepActorAfterGetDemo();

protected:
    // 0x38: cleared once the get demo has been started; selects the first-get demo flow.
    bool mIsFirstGetAttempt = true;
};
KSYS_CHECK_SIZE_NX150(GetItemNormal, 0x40);

}  // namespace uking::ai
