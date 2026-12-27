#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {

/// Queue state shared by the requests processed by NavMeshQueryRequestPool.
class NavMeshQueryRequestBase {
public:
    enum class State : u8 { Idle, Queued, Finished };

    virtual ~NavMeshQueryRequestBase() = default;

    State mState = State::Idle;
    /// Destruction is deferred until the pool consumes the request.
    bool mDestroyRequested = false;
};

}  // namespace ksys::phys
