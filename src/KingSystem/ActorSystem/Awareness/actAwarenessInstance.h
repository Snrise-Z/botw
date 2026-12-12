#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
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

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

    /* 0x08 */ AwarenessSourcePool mSourcePool;
    /* 0x28 */ u8 _28[0x260 - 0x28];
    /* 0x260 */ AwarenessSightSensor* mSightSensor{};
    /* 0x268 */ AwarenessHearingSensor* mHearingSensor{};
    /* 0x270 */ AwarenessSenseSensor* mSenseSensor{};
    /* 0x278 */ AwarenessWorrySensor* mWorrySensor{};
    /* 0x280 */ u8 _280[0x334 - 0x280];
    /* 0x334 */ s8 _334;
    /* 0x338 */ u32 _338;
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
