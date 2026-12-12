#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::phys {

/// Partial definition. Only the members used by decompiled code so far are modelled; the class
/// itself and its remaining fields are still undecompiled.
class NavMeshCharacter {
public:
    sead::Vector3f& getPosition() { return mPosition; }

    /// The low 16 bits hold the id of the nav mesh data queried for the current ground.
    u32 getNavMeshInfo() const { return mNavMeshInfo; }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x248];
    sead::Vector3f mPosition;  // 0x248
    u8 _254[0x50];
    volatile u32 mNavMeshInfo;  // 0x2a4
};

}  // namespace ksys::phys
