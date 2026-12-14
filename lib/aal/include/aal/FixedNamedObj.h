#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "aal/NamedObj.h"

namespace aal {

/// A named object whose name is stored in a fixed-size buffer owned by the object.
template <s32 L>
class FixedNamedObj : public NamedObj {
public:
    FixedNamedObj() = default;
    ~FixedNamedObj() override = default;

    void setObjName(const sead::SafeStringBase<char>& name) override;

protected:
    sead::FixedSafeString<L> mName;  // 0x18
};

}  // namespace aal
