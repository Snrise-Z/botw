#pragma once

namespace ksys::map {

class ActorPreLoadTask;

/// Allocates ActorPreLoadTask objects out of the pool embedded in ActorPreLoadMgr.
class ActorPreLoadTaskMgr {
public:
    ActorPreLoadTask* makeTaskMaybe();
};

}  // namespace ksys::map
