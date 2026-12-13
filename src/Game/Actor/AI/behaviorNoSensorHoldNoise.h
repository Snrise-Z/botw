#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class NoSensorHoldNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NoSensorHoldNoise, ksys::act::ai::Behavior)
public:
    explicit NoSensorHoldNoise(const InitArg& arg);

    void enter() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(NoSensorHoldNoise, 0x40);

}  // namespace uking::behavior
