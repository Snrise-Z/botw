#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForceSetPlayerRestartPosAngle : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForceSetPlayerRestartPosAngle, ksys::act::ai::Action)
public:
    explicit ForceSetPlayerRestartPosAngle(const InitArg& arg);
    ~ForceSetPlayerRestartPosAngle() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    /// Sets the player's restart position and Y angle to those of the linked map object.
    void setPlayerRestartPosFromLinkObj();

    // dynamic_param at offset 0x20
    sead::SafeString mUniqueName_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mAnchorName_d{};
};

KSYS_CHECK_SIZE_NX150(ForceSetPlayerRestartPosAngle, 0x40);

}  // namespace uking::action
