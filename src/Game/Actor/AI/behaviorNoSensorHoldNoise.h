#pragma once

#include "Game/Actor/AI/behaviorNoSensorNoiseBase.h"

namespace uking::behavior {

class NoSensorHoldNoise : public NoSensorNoiseBase {
    SEAD_RTTI_OVERRIDE(NoSensorHoldNoise, NoSensorNoiseBase)
public:
    explicit NoSensorHoldNoise(const InitArg& arg);

    void enter() override;
};
KSYS_CHECK_SIZE_NX150(NoSensorHoldNoise, 0x40);

}  // namespace uking::behavior
