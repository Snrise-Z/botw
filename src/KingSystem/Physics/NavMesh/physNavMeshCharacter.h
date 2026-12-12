#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::phys {

/// Partial definition. Only the members used by decompiled code so far are modelled; the class
/// itself and its remaining fields are still undecompiled.
class NavMeshCharacter {
public:
    sead::Vector3f& getPosition() { return mPosition; }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x248];
    sead::Vector3f mPosition;  // 0x248
};

}  // namespace ksys::phys
