#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DemoForceSetPlayerSavePosAngle : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoForceSetPlayerSavePosAngle, ksys::act::ai::Action)
public:
    explicit DemoForceSetPlayerSavePosAngle(const InitArg& arg);
    ~DemoForceSetPlayerSavePosAngle() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    /// Sets the player's saved position and Y angle to those of the linked map object.
    virtual void setPlayerSavePosFromLinkedObj();

    // dynamic_param at offset 0x20
    sead::SafeString mUniqueName_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mAnchorName_d{};
};
KSYS_CHECK_SIZE_NX150(DemoForceSetPlayerSavePosAngle, 0x40);

}  // namespace uking::action
