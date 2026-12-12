#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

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

}  // namespace ksys::act
