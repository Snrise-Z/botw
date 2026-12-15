#pragma once

#include <prim/seadSafeString.h>

namespace aal {

/// Base class for objects that have a name.
class NamedObj {
public:
    NamedObj() : mObjName("") {}
    NamedObj(const sead::SafeStringBase<char>& name) : mObjName("") { mObjName = name; }
    virtual ~NamedObj() = default;
    virtual void setObjName(const sead::SafeStringBase<char>& name);

    const sead::SafeStringBase<char>& getObjName() const { return mObjName; }

protected:
    sead::SafeStringBase<char> mObjName;  // 0x08
};
static_assert(sizeof(NamedObj) == 0x18, "aal::NamedObj size mismatch");

}  // namespace aal
