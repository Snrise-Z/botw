#pragma once

#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::ai {

/// Also accepts non-dynamic contacts on the layer enabled by the giant's body filter.
class GiantHeavyBodyOrLayerContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
public:
    bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                const ksys::phys::ContactPointInfo::Event& event) override;

    /* 0x08 */ f32 mMassLimit = sead::Mathf::infinity();
};
KSYS_CHECK_SIZE_NX150(GiantHeavyBodyOrLayerContactCallback, 0x10);

}  // namespace uking::ai
