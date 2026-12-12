#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Base class for the parameter structs that awareness sensors fill in when they are asked for
/// their current range. Concrete sensors use the RTTI machinery to check the concrete type.
class AwarenessSensorParam {
    SEAD_RTTI_BASE(AwarenessSensorParam)
public:
    virtual ~AwarenessSensorParam() = default;
};
KSYS_CHECK_SIZE_NX150(AwarenessSensorParam, 0x8);

class AwarenessSightSensorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessSightSensorParam, AwarenessSensorParam)
public:
    ~AwarenessSightSensorParam() override = default;

    /* 0x08 */ f32 mRadius{};
    /* 0x0c */ s32 _c{};
    /* 0x10 */ f32 _10{};
    /* 0x14 */ f32 _14{};
    /* 0x18 */ f32 _18{};
    /* 0x1c */ f32 _1c{};
    /* 0x20 */ f32 mFarRadius{};
    /* 0x24 */ s32 _24{};
    /* 0x28 */ f32 _28{};
    /* 0x2c */ f32 _2c{};
    /* 0x30 */ f32 _30{};
    /* 0x34 */ f32 _34{};
    /* 0x38 */ f32 _38{};
    /* 0x3c */ f32 _3c{-1.0f};
    /* 0x40 */ bool _40{};
    /* 0x44 */ s32 _44{};
    /* 0x48 */ s32 _48{};
};
KSYS_CHECK_SIZE_NX150(AwarenessSightSensorParam, 0x50);

class AwarenessHearingSensorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessHearingSensorParam, AwarenessSensorParam)
public:
    ~AwarenessHearingSensorParam() override = default;

    /* 0x08 */ f32 mRadius{};
    /* 0x0c */ f32 _c{};
    /* 0x10 */ f32 _10{};
    /* 0x14 */ f32 _14{};
    /* 0x18 */ f32 _18{};
    /* 0x1c */ s32 _1c{};
};
KSYS_CHECK_SIZE_NX150(AwarenessHearingSensorParam, 0x20);

class AwarenessWorrySensorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessWorrySensorParam, AwarenessSensorParam)
public:
    ~AwarenessWorrySensorParam() override = default;

    /* 0x08 */ f32 mRadius{};
};
KSYS_CHECK_SIZE_NX150(AwarenessWorrySensorParam, 0x10);

/// Sensors owned by an AwarenessInstance. Only the interface used by AIs is declared here; the
/// rest of the class (and its implementation) is not decompiled yet.
class AwarenessSightSensor {
    SEAD_RTTI_BASE(AwarenessSightSensor)
public:
    virtual ~AwarenessSightSensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

class AwarenessHearingSensor {
    SEAD_RTTI_BASE(AwarenessHearingSensor)
public:
    virtual ~AwarenessHearingSensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

class AwarenessSenseSensor {
    SEAD_RTTI_BASE(AwarenessSenseSensor)
public:
    virtual ~AwarenessSenseSensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

class AwarenessWorrySensor {
    SEAD_RTTI_BASE(AwarenessWorrySensor)
public:
    virtual ~AwarenessWorrySensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

}  // namespace ksys::act
