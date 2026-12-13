#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// Name (and a couple of flags) that identifies a chemical element.
class ElementName {
public:
    ElementName();
    virtual ~ElementName() = default;

    sead::SafeStringBase<char> mName;  // 0x08
    u32 mType;                         // 0x18

private:
    u64 _20;  // 0x20
    u64 _28;  // 0x28
    u64 _30;  // 0x30
};
KSYS_CHECK_SIZE_NX150(ElementName, 0x38);

}  // namespace ksys::chm
