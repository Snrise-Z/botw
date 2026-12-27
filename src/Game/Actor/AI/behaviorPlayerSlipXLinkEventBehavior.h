#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Tracks ragdoll contact and speed to control the PlayerRolldown sound.
class PlayerSlipXLinkEventBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerSlipXLinkEventBehavior, ksys::act::ai::Behavior)
public:
    explicit PlayerSlipXLinkEventBehavior(const InitArg& arg);
    ~PlayerSlipXLinkEventBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ eft::Effect mRollSound;
    /* 0x48 */ u32 mContactFrames{};
    /* 0x4c */ u32 mNoContactFrames{};
    /// Period in contact frames of the PlayerRolldown sound's volume modulation.
    /* 0x50 */ u8 mVolumePeriod{};
    /* 0x51 */ bool mRolling{};
};
KSYS_CHECK_SIZE_NX150(PlayerSlipXLinkEventBehavior, 0x58);

}  // namespace uking::behavior
