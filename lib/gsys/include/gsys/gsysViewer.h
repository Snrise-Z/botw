#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace gsys {

/// The global viewer of the rendering system. It has no data members of its own; the singleton
/// only provides a well-known object for the rest of the rendering code to hang behavior off.
class Viewer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Viewer)

public:
    Viewer() = default;
    virtual ~Viewer();
};

}  // namespace gsys
