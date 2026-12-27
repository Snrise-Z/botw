#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSightSensorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessSightSensorParam, AwarenessSensorParam)
public:
    ~AwarenessSightSensorParam() override = default;

    /* 0x08 */ f32 mRadius{};
    /// Cosine of the sight cone's half-angle; the target must be within the cone.
    /* 0x0c */ f32 mConeCos{};
    /* 0x10 */ f32 _10{};
    /* 0x14 */ f32 _14{};
    /* 0x18 */ f32 _18{};
    /* 0x1c */ f32 _1c{};
    /* 0x20 */ f32 mAlertRadius{};
    /* 0x24 */ f32 mAlertAngle{};
    /* 0x28 */ f32 mAlertHeightMax{};
    /* 0x2c */ f32 mAlertHeightMin{};
    /* 0x30 */ f32 _30{};
    /* 0x34 */ f32 _34{};
    /* 0x38 */ f32 _38{};
    /* 0x3c */ f32 _3c{-1.0f};
    /* 0x40 */ bool _40{};
    /* 0x44 */ s32 _44{};
    /* 0x48 */ s32 _48{};
};
KSYS_CHECK_SIZE_NX150(AwarenessSightSensorParam, 0x50);

}  // namespace ksys::act
