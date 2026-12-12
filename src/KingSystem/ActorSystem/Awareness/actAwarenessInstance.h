#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Per-actor awareness state. Only the parts used by decompiled code are modelled so far.
class AwarenessInstance {
public:
    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }
    AwarenessSensor* getSensor(s32 index) { return mSensors[index]; }
    const AwarenessSensor* getSensor(s32 index) const { return mSensors[index]; }

    static constexpr s32 cNumSensors = 4;

    /* 0x08 */ AwarenessSourcePool mSourcePool;
    /* 0x28 */ u8 _28[0x260 - 0x28];
    /* 0x260 */ AwarenessSensor* mSensors[cNumSensors]{};
    /* 0x280 */ u8 _280[0x334 - 0x280];
    /* 0x334 */ s8 _334{};
    /* 0x338 */ u32 _338{};
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
