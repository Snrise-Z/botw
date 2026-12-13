#pragma once

#include <prim/seadSafeString.h>

namespace aal {

/// Base class for objects that have a name.
class NamedObj {
public:
    NamedObj() : mName("") {}
    virtual ~NamedObj() = default;

    virtual void setObjName(const sead::SafeString& name);

protected:
    sead::SafeString mName;  // 0x08
};
static_assert(sizeof(NamedObj) == 0x18, "aal::NamedObj size mismatch");

}  // namespace aal
