#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace aal {

class Group;

/// Enforces the active and request sound limits of a group.
class GroupLimiter {
public:
    GroupLimiter();
    virtual ~GroupLimiter();

    void initialize(Group* group, sead::Heap* heap);
    void finalize();
    void calc();

    s32 calcActiveSoundLimit();
    s32 calcRequestSoundLimit();

private:
    // Members are not modelled in full yet; only the size is known from the allocation site.
    u8 _8[0x80];  // 0x08
};
static_assert(sizeof(GroupLimiter) == 0x88, "aal::GroupLimiter size mismatch");

}  // namespace aal
