#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessWorrySensorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessWorrySensorParam, AwarenessSensorParam)
public:
    ~AwarenessWorrySensorParam() override = default;

    /* 0x08 */ f32 mRadius{};
};
KSYS_CHECK_SIZE_NX150(AwarenessWorrySensorParam, 0x10);

}  // namespace ksys::act
