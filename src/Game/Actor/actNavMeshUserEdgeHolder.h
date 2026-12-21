#pragma once

#include "Game/Actor/actNavMeshUserEdge.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Owns a single nav mesh user edge. UserEdgeActor holds an array of these.
class NavMeshUserEdgeHolder {
public:
    NavMeshUserEdgeHolder();
    virtual ~NavMeshUserEdgeHolder();

    NavMeshUserEdge& getEdge() { return mEdge; }

private:
    NavMeshUserEdge mEdge;  // 0x08
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdgeHolder, 0xa0);

}  // namespace uking::act
