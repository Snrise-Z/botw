#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PlayerTriggerNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerTriggerNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerTriggerNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mNoiseValue{};
    /* 0x30 */ bool mFirstFrame{true};
};
KSYS_CHECK_SIZE_NX150(PlayerTriggerNoise, 0x38);

}  // namespace uking::behavior
