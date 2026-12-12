#pragma once

#include <Havok/Common/Base/Memory/Router/hkMemoryRouter.h>
#include <Havok/Common/Base/Object/hkReferencedObject.h>

class hkaiWorldCinfo;
class hkaiWorldListener;

/// Partial stub. Only the parts used by the game's HavokAI system are modelled.
class hkaiWorld : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaiWorld)

    explicit hkaiWorld(const hkaiWorldCinfo& cinfo);

    void addListener(hkaiWorldListener* listener);
    void removeListener(hkaiWorldListener* listener);
};
