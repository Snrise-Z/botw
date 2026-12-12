#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSightSensor;
class AwarenessHearingSensor;
class AwarenessSenseSensor;
class AwarenessWorrySensor;

// FIXME
class AwarenessInstance {
public:
    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    u8 _8[0x260 - 0x8];
    /* 0x260 */ AwarenessSightSensor* mSightSensor{};
    /* 0x268 */ AwarenessHearingSensor* mHearingSensor{};
    /* 0x270 */ AwarenessSenseSensor* mSenseSensor{};
    /* 0x278 */ AwarenessWorrySensor* mWorrySensor{};
    u8 _280[0x334 - 0x280];
    s8 _334;
    u32 _338;
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
