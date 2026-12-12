#pragma once

#include "Game/Actor/Action/actionLookAtObject.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LookAtObjectSeachAwareness : public LookAtObject {
    SEAD_RTTI_OVERRIDE(LookAtObjectSeachAwareness, LookAtObject)
public:
    explicit LookAtObjectSeachAwareness(const InitArg& arg);
    ~LookAtObjectSeachAwareness() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    bool findLookAtTarget(ksys::act::BaseProcLink* link, sead::Vector3f* pos,
                          const sead::SafeString& actor_name,
                          const sead::SafeString& unique_name) override;

    // dynamic_param at offset 0xc8
    bool* mIsRetrySearchBaseProc_d{};
};
KSYS_CHECK_SIZE_NX150(LookAtObjectSeachAwareness, 0xd0);

}  // namespace uking::action
