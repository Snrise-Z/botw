#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessInstance;
class AwarenessSource;

/// Selects which AwarenessSource objects an AwarenessSourcePool returns.
class AwarenessFilter {
public:
    AwarenessFilter() = default;
    virtual ~AwarenessFilter();
    virtual bool isMatch(AwarenessSource* source) = 0;

    friend class AwarenessInstance;

    /// Index of the last source that was returned; -1 before the first search.
    /* 0x08 */ s32 mIndex = -1;

protected:
    /// Node used to link the filter into the awareness instance's list of active filters.
    /* 0x10 */ sead::ListNode mListNode;
    /* 0x20 */ AwarenessInstance* mOwner = nullptr;
};
KSYS_CHECK_SIZE_NX150(AwarenessFilter, 0x28);

}  // namespace ksys::act
