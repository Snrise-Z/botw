#pragma once

#include <Havok/AI/World/hkaiWorldListener.h>
#include <Havok/Common/Base/Object/hkReferencedObject.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Partial definition. Only the base classes and size are modelled so far.
class HavokAINavMeshChangeTracker : public hkReferencedObject, public hkaiWorldListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(HavokAINavMeshChangeTracker)

    HavokAINavMeshChangeTracker();

private:
    u8 _18[0x60 - 0x18];
};
KSYS_CHECK_SIZE_NX150(HavokAINavMeshChangeTracker, 0x60);

}  // namespace ksys::phys
