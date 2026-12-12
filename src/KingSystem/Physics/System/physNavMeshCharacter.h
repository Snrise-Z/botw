#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>

namespace ksys::phys {

/// NavMesh character. Only the members that decompiled code needs so far are modelled; the rest of
/// the layout is still unknown.
class NavMeshCharacter {
public:
    /// Returns the character's state while holding the lock.
    /// The meaning of the state values has not been decompiled yet.
    u8 getState() const {
        mCS.lock();
        const u8 state = mState;
        mCS.unlock();
        return state;
    }

private:
    u8 _0[0x1e0];                       // 0x0
    mutable sead::CriticalSection mCS;  // 0x1e0
    u8 _220[0x74];                      // 0x220
    u8 mState;                          // 0x294
};

}  // namespace ksys::phys
