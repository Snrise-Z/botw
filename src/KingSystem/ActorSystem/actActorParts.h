#pragma once

#include <container/seadListImpl.h>

namespace ksys::act {

/// A collection of parts actors owned by an actor, looked up by parts name.
/// Only the layout needed so far is modelled here.
class ActorParts : public sead::ListImpl {
public:
    ActorParts() = default;
};

}  // namespace ksys::act
