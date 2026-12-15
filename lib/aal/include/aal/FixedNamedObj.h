#pragma once

#include <prim/seadSafeString.h>

#include "aal/NamedObj.h"

namespace aal {

/// A NamedObj that stores its name in an inline fixed-size buffer instead of an external string.
template <s32 N>
class FixedNamedObj : public NamedObj {
public:
    FixedNamedObj() {}

    FixedNamedObj(const sead::SafeStringBase<char>& name) : NamedObj(name) { setObjName(name); }

    __attribute__((always_inline)) void
    setObjName(const sead::SafeStringBase<char>& name) override {
        mFixedName = name;
        mObjName = mFixedName;
    }

private:
    sead::FixedSafeString<N> mFixedName;  // 0x18
};

}  // namespace aal
