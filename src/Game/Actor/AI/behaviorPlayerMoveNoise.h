#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PlayerMoveNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerMoveNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerMoveNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mNoiseValue{};
    /* 0x30 */ const f32* mMaxSpeed{};
    /* 0x38 */ const f32* mMaxNoise{};
    /* 0x40 */ const bool* mIsVec3{};
};
KSYS_CHECK_SIZE_NX150(PlayerMoveNoise, 0x48);

}  // namespace uking::behavior
