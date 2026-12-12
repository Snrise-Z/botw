#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class RigidBody;
enum class NavMeshType;
enum class NavMeshSubMaterial;

/// The Havok AI navigation mesh body that owns the nav mesh obstacle/silhouette generators
/// for a rigid body.
///
/// Partial definition. Only the members and methods used by NavMeshSystem are modelled; the
/// rest of the class is still undecompiled.
class NavMeshBody {
    SEAD_RTTI_BASE(NavMeshBody)
public:
    NavMeshBody();
    virtual ~NavMeshBody();

    /// Releases the Havok references held by the body.
    void release();

    /// Creates the nav mesh generators for the given rigid body.
    void setRigidBody(RigidBody* body, NavMeshType type, bool flag, NavMeshSubMaterial sub_material,
                      u32 unk, const sead::SafeString& name);

private:
    u8 _8[0x50];                // 0x08
    sead::CriticalSection mCS;  // 0x58
    u8 _98[0x18];               // 0x98
};
KSYS_CHECK_SIZE_NX150(NavMeshBody, 0xb0);

}  // namespace ksys::phys
