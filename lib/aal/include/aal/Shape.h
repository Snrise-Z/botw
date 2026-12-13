#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

#include "aal/NamedObj.h"

namespace aal {

/// A sound shape. Only the members used by decompiled code are modelled for now.
class Shape : public NamedObj {
private:
    // The intermediate bases of the shape are not modelled yet.
    u8 _18[0x30];  // 0x18

public:
    /// Releases the resources owned by this shape.
    void destroy();

    sead::ListNode mListNode;  // 0x48
};

}  // namespace aal
