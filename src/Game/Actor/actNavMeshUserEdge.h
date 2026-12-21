#pragma once

#include <Havok/Common/Base/Container/Array/hkArray.h>

#include "Game/Actor/actNavMeshUserEdgeConfig.h"
#include "Game/Actor/actNavMeshUserEdgeEntry.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A nav mesh user edge: the quad that cuts a passage into the Havok AI navigation mesh, plus the
/// Havok AI array that owns the mesh edge records it produced.
class NavMeshUserEdge : public NavMeshUserEdgeConfig {
public:
    NavMeshUserEdge(const NavMeshUserEdgeConfig& config);
    ~NavMeshUserEdge();

    /// Removes the edge from the Havok AI nav mesh system it registered itself with.
    void release();

    /// Registers the edge with the Havok AI nav mesh manager @a manager (or updates its
    /// registration if it is already registered).
    void registerWith(void* manager);

private:
    /* 0x60 */ hkArray<NavMeshUserEdgeEntry> mEntries;
    /* 0x70 */ void* mRegisteredWith = nullptr;
    /* 0x78 */ void* mListNode = nullptr;
    /* 0x80 */ u32 mRegistrationFlags = 0;
    /* 0x88 */ u64 mRegistrationData0 = 0;
    /* 0x90 */ u64 mRegistrationData1 = 0;
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdge, 0x98);

/// Adds @a edge to the Havok AI nav mesh manager @a manager.
void registerNavMeshUserEdge(void* manager, NavMeshUserEdge* edge);
/// Updates the registration of @a edge with the manager it is already registered with.
void reregisterNavMeshUserEdge(void* manager, NavMeshUserEdge* edge);
/// The Havok AI nav mesh manager that new user edges register themselves with.
extern void* gNavMeshUserEdgeManager;

/// Unregisters a nav mesh user edge from the Havok AI manager @a manager it was registered with.
void unregisterNavMeshUserEdge(void* manager, NavMeshUserEdge* edge, bool force);

}  // namespace uking::act
