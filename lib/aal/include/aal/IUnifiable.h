#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVectorFwd.h>

namespace aal {

class Listener;

/// Interface for objects whose position takes part in unified-audio placement.
class IUnifiable {
public:
    IUnifiable() : mListNode(), mSelf(this), mList(nullptr) {}

    virtual ~IUnifiable() { ; }

    /// Computes the object position relative to @p listener. Returns whether a position was
    /// produced.
    virtual bool calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                        sead::Vector3f* anglePos) {
        return false;
    }

protected:
    friend class SpeakerBalanceUnifier;

    sead::ListNode mListNode;  // 0x08
    IUnifiable* mSelf;         // 0x18 (points back to this object's IUnifiable interface)
    sead::ListImpl* mList;     // 0x20
};

}  // namespace aal
