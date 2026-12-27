#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace aal {

/// Optional hooks run before and after the group manager updates the group tree.
class GroupCallback {
public:
    SEAD_RTTI_BASE(GroupCallback)

    virtual ~GroupCallback();
    virtual void preCalc();
    virtual void postCalc();
};

}  // namespace aal
