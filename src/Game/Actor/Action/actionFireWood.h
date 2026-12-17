#pragma once

#include "Game/Actor/Action/actionFireBurnBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FireWood : public FireBurnBase {
    SEAD_RTTI_OVERRIDE(FireWood, FireBurnBase)
public:
    explicit FireWood(const InitArg& arg);
    ~FireWood() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void setBurning(bool burning) override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Returns whether the burning actor is allowed to trigger the Demo007_1 event.
    virtual bool canTriggerDemo();

    // aitree_variable at offset 0x38
    bool* mIsDrop_a{};
    // 0x40
    bool mIsDemoTriggered{};
};
KSYS_CHECK_SIZE_NX150(FireWood, 0x48);

}  // namespace uking::action
