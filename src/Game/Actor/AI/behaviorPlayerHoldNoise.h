#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PlayerHoldNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerHoldNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerHoldNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mNoiseValue{};
};
KSYS_CHECK_SIZE_NX150(PlayerHoldNoise, 0x30);

}  // namespace uking::behavior
