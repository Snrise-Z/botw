#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

#include "aal/NamedObj.h"

namespace aal {

/// A listener. Only the members used by decompiled code are modelled.
class Listener : public NamedObj {
private:
    u8 _18[0x40];  // 0x018 (members not modelled yet)

public:
    f32 mVolume;            // 0x58
    f32 mChannelVolume[6];  // 0x5c

private:
    u8 _74[0x1b0 - 0x74];  // 0x074 (members not modelled yet)

public:
    Listener();
    virtual ~Listener();
    void setObjName(const sead::SafeStringBase<char>& name) override;

    sead::ListNode mListNode;  // 0x1b0
};

static_assert(sizeof(Listener) == 0x1c0, "aal::Listener size mismatch");

}  // namespace aal
