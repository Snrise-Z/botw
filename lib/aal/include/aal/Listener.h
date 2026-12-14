#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVectorFwd.h>

#include "aal/NamedObj.h"

namespace aal {

class UnifiablePosition;

/// A listener. Only the members used by decompiled code are modelled.
class Listener : public NamedObj {
    friend class UnifiablePosition;

private:
    u8 _18[0xf0 - 0x18];         // 0x018 (members not modelled yet)
    bool mIsDirectivityEnabled;  // 0x0f0
    u8 _f1[0x1b0 - 0xf1];        // 0x0f1

public:
    Listener();
    virtual ~Listener();
    void setObjName(const sead::SafeStringBase<char>& name) override;

    /// Writes the position relative to the listener to @p out.
    void calcLocalPosition(sead::Vector3f* out, const sead::Vector3f& pos) const;
    /// Writes the position relative to the listener, rotated by the listener's angle, to @p out.
    void calcLocalPositionForAngle(sead::Vector3f* out, const sead::Vector3f& pos) const;

    sead::ListNode mListNode;  // 0x1b0
};

static_assert(sizeof(Listener) == 0x1c0, "aal::Listener size mismatch");

}  // namespace aal
