#pragma once

#include <prim/seadSafeString.h>

#include "aal/NamedObj.h"

namespace aal {

/// A named object that stores its name in a fixed-size inline buffer.
template <s32 L>
class FixedNamedObj : public NamedObj {
public:
    FixedNamedObj() = default;

    void setObjName(const sead::SafeStringBase<char>& name) override;

protected:
    sead::FixedSafeString<L> mName;  // 0x18
};

template <s32 L>
void FixedNamedObj<L>::setObjName(const sead::SafeStringBase<char>& name) {
    mName = name;
    mObjName = mName;
}

}  // namespace aal
