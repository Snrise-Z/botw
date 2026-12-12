#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>

namespace ksys::phys {

/// Partial definition. Only the members used by decompiled code so far are modelled; the class
/// itself and its remaining fields are still undecompiled.
class NavMeshCharacter {
public:
    sead::Vector3f& getPosition() { return mPosition; }

    /// Returns the character's state while holding the lock.
    /// The meaning of the state values has not been decompiled yet.
    u8 getState() const {
        mCS.lock();
        const u8 state = mState;
        mCS.unlock();
        return state;
    }

    /// The low 16 bits hold the id of the nav mesh data queried for the current ground.
    u32 getNavMeshInfo() const { return mNavMeshInfo; }

    f32 getSearchRadius() const { return mSearchRadius; }
    f32 getSearchRadiusScale() const { return mSearchRadiusScale; }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x1e0];                       // 0x0
    mutable sead::CriticalSection mCS;  // 0x1e0
    u8 _220[0x28];                      // 0x220
    sead::Vector3f mPosition;           // 0x248
    u8 _254[0x40];                      // 0x254
    u8 mState;                          // 0x294
    u8 _295[0xf];                       // 0x295
    volatile u32 mNavMeshInfo;          // 0x2a4
    f32 mSearchRadius;                  // 0x2a8
    f32 mSearchRadiusScale;             // 0x2ac
};

}  // namespace ksys::phys
