#pragma once

#include "KingSystem/Physics/NavMesh/physNavMeshBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A navigation mesh body paired with a rigid body. NavMeshSystem keeps a pool of these for
/// the nav mesh cut bodies it creates for the open world.
///
/// Partial definition. Only the members and methods used by NavMeshSystem are modelled; the
/// rest of the class is still undecompiled.
class NavMeshBodyRigidBody {
public:
    NavMeshBodyRigidBody();
    ~NavMeshBodyRigidBody();

private:
    friend class NavMeshSystem;

    NavMeshBody mBody;        // 0x00
    RigidBody* mRigidBody{};  // 0xb0
    UserTag mUserTag;         // 0xb8
    u8 _c0[0x260 - 0xc0];     // 0xc0
};
KSYS_CHECK_SIZE_NX150(NavMeshBodyRigidBody, 0x260);

inline NavMeshBodyRigidBody::~NavMeshBodyRigidBody() {
    mBody.release();

    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
    }
    mRigidBody = nullptr;
}

}  // namespace ksys::phys
