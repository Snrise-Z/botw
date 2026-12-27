#pragma once

#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class HavokAI;

/// An asynchronous request run by the Havok AI system.
class NavMeshQueryRequest : public NavMeshQueryRequestBase {
public:
    virtual void reset() { mState = State::Idle; }
    virtual void execute(HavokAI* havok_ai) = 0;

    bool isFinished() const { return mState == State::Finished; }
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryRequest, 0x10);

}  // namespace ksys::phys
