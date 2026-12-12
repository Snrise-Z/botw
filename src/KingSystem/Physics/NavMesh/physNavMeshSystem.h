#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class NavMeshBodyRigidBody;

/// The singleton that manages the nav mesh cut bodies used by the open world.
class NavMeshSystem {
    SEAD_SINGLETON_DISPOSER(NavMeshSystem)
public:
    NavMeshSystem();
    ~NavMeshSystem();

    void init(sead::Heap* heap);

private:
    u32 mCount{};                     // 0x20
    NavMeshBodyRigidBody* mBodies{};  // 0x28
};
KSYS_CHECK_SIZE_NX150(NavMeshSystem, 0x30);

}  // namespace ksys::phys
