#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVectorFwd.h>

namespace aal {

class Listener;

/// Interface for objects whose position takes part in unified-audio placement.
class IUnifiable {
public:
    // NON_MATCHING: the original base-object destructor performs a redundant vtable update that
    // the compiler omits; the destructor body is empty either way.
    virtual ~IUnifiable() = default;

    /// Computes the object position relative to @p listener. Returns whether a position was
    /// produced.
    virtual bool calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                        sead::Vector3f* anglePos) {
        return false;
    }

protected:
    sead::ListNode mListNode;  // 0x08
    u8 _18[8];                 // 0x18
    sead::ListImpl* mList;     // 0x20
};

}  // namespace aal
