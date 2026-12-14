#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Element names used by the attenuation XML files.
class AttenuationXml {
public:
    struct UnitDistanceCurveElmType {
        enum Type : s32 {
            CurveType = 0,
            StartValue = 1,
            EndValue = 2,
            HoldDistance = 3,
            UnitDistance = 4,
            DecayRatio = 5,
            CullingStartDistance = 6,
        };

        static const char* text_(s32 type);
    };
};

}  // namespace aal
