#include "KingSystem/Physics/NavMesh/physNavMeshSystem.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/NavMesh/physNavMeshBody.h"
#include "KingSystem/Physics/NavMesh/physNavMeshBodyRigidBody.h"
#include "KingSystem/Physics/RigidBody/Shape/physBoxShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"

namespace ksys::phys {

SEAD_SINGLETON_DISPOSER_IMPL(NavMeshSystem)

NavMeshSystem::NavMeshSystem() = default;

NavMeshSystem::~NavMeshSystem() {
    if (mBodies) {
        delete[] mBodies;
        mBodies = nullptr;
        mCount = 0;
    }
}

// NON_MATCHING: the same operations are performed, but the compiler keeps the newly created
// rigid body in a register for the generator call where the original reloads it from the element,
// and it allocates the loop pointer and counter differently. These register allocation and
// scheduling differences account for the one-instruction size difference.
void NavMeshSystem::init(sead::Heap* heap) {
    if (auto* bodies = new (heap, 8, std::nothrow) NavMeshBodyRigidBody[20]) {
        mCount = 20;
        mBodies = bodies;
    }

    NavMeshBodyRigidBody* element = mBodies;
    for (u32 i = mCount; i != 0; --i, ++element) {
        BoxParam param;
        param.name = "NavMeshGrassFire";
        param.motion_type = MotionType::Keyframed;
        param.contact_layer = ContactLayer::EntityNoHit;

        auto* rigid_body = BoxRigidBody::make(&param, heap);
        element->mRigidBody = rigid_body;
        rigid_body->setUserTag(&element->mUserTag);
        element->mBody.setRigidBody(rigid_body, NavMeshType::STATIC_WALKABLE_AND_CUTTING, true,
                                    NavMeshSubMaterial::Fire, 0, "NavMeshGrassFire");
    }
}

}  // namespace ksys::phys
