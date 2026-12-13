#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Base class for awareness filters. Filters are stored in a linked list owned by
/// an awareness manager (see mOwner).
class AwarenessFilter {
public:
    virtual ~AwarenessFilter();

private:
    /* 0x08 */ u8 _8[0x18];
    /* 0x20 */ void* mOwner;
};
KSYS_CHECK_SIZE_NX150(AwarenessFilter, 0x28);

}  // namespace ksys::act
