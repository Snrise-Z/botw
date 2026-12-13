#pragma once

#include <container/seadPtrArray.h>
#include "KingSystem/Physics/physDefines.h"

class hkpRigidBody;

namespace ksys::phys {

class RigidBody;

/// Collects rigid bodies that are to be removed from the Havok world immediately.
class RigidBodyBatch {
    friend class RigidBody;

public:
    virtual ~RigidBodyBatch();

    /// Remove the collected bodies from the world and replace their motions.
    void flush();

private:
    sead::PtrArray<hkpRigidBody> mBodies;        // 0x08
    hkpRigidBody* mBodiesBuffer[0x80];           // 0x18
    sead::PtrArray<hkpRigidBody> mMotionBodies;  // 0x418
    hkpRigidBody* mMotionBodiesBuffer[0x80];     // 0x428
    ContactLayerType mLayerType;                 // 0x828
};

}  // namespace ksys::phys
