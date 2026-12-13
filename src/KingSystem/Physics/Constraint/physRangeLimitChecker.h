#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Base class for the constraint break checkers.
class RangeLimitChecker {
    SEAD_RTTI_BASE(RangeLimitChecker)
public:
    virtual ~RangeLimitChecker();

private:
    void* _8;   // 0x8
    void* _10;  // 0x10
    void* _18;  // 0x18
};

}  // namespace ksys::phys
