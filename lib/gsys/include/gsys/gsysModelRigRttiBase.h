#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace gsys {

/// Stand-in for the RTTI root of ModelRig's base class (agl::env::EnvObj). The agl stub only
/// declares EnvObj's virtual RTTI methods, not the static helpers that the sead RTTI macros need,
/// so ModelRig's runtime type info is rooted here instead.
class ModelRigRttiBase {
public:
    SEAD_RTTI_BASE(ModelRigRttiBase)
};

}  // namespace gsys
