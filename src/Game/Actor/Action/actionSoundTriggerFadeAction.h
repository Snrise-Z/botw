#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace xlink2 {
class UserInstance;
}

namespace uking::action {

class SoundTriggerFadeAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SoundTriggerFadeAction, ksys::act::ai::Action)
public:
    explicit SoundTriggerFadeAction(const InitArg& arg);
    ~SoundTriggerFadeAction() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    /// Fades the sound event that `user` is currently emitting, if any.
    bool fadeSoundHandle(xlink2::UserInstance* user);

    // dynamic_param at offset 0x20
    sead::SafeString mSound_d{};
};
KSYS_CHECK_SIZE_NX150(SoundTriggerFadeAction, 0x30);

}  // namespace uking::action
