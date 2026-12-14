#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace gsys {

/// Global debug controller of the rendering system. Like Viewer it holds no data members of its
/// own; it only provides a stable hostio node for the debug menu.
class DebugCtrl : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(DebugCtrl)

public:
    DebugCtrl() = default;
    virtual ~DebugCtrl();
};

}  // namespace gsys
