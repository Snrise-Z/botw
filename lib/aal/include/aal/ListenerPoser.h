#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

#include "aal/NamedObj.h"

namespace aal {

/// Something that can position a listener. Only the members used by decompiled
/// code are modelled.
class ListenerPoser : public NamedObj {
private:
    u8 _18[0x60 - 0x18];  // 0x018 (members not modelled yet)

public:
    explicit ListenerPoser(const sead::SafeStringBase<char>& name);
    virtual ~ListenerPoser();

    sead::ListNode mListNode;  // 0x60
};

}  // namespace aal
