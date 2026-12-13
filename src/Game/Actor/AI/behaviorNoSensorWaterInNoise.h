#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class NoSensorWaterInNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NoSensorWaterInNoise, ksys::act::ai::Behavior)
public:
    explicit NoSensorWaterInNoise(const InitArg& arg);

    void enter() override;
    void calc() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(NoSensorWaterInNoise, 0x40);

}  // namespace uking::behavior
