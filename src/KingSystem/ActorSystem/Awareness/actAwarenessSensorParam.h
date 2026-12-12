#pragma once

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

}  // namespace ksys::act
