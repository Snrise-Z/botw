#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace aal {

/// Argument passed to an FX object's initialize() method.
class FxInitializeArg {
public:
    SEAD_RTTI_BASE(FxInitializeArg)

    FxInitializeArg() = default;
    virtual ~FxInitializeArg() = default;
    virtual void save();

    f32 mValue;  // 0x08
};
static_assert(sizeof(FxInitializeArg) == 0x10, "aal::FxInitializeArg size mismatch");

}  // namespace aal
