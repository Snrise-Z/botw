#pragma once

#include <prim/seadSafeString.h>

namespace aal {

/// Base class for objects that have a name.
class NamedObj {
public:
    virtual ~NamedObj();
    virtual void setObjName(const sead::SafeStringBase<char>& name);

    const sead::SafeStringBase<char>& getObjName() const { return mObjName; }

protected:
    sead::SafeStringBase<char> mObjName;  // 0x08
};

}  // namespace aal
