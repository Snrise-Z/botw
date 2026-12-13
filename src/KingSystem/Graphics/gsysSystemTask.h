#pragma once

#include <container/seadSafeArray.h>
#include <framework/seadMethodTree.h>
#include <framework/seadTaskBase.h>
#include <hostio/seadHostIONode.h>

namespace uking::frm {
class RootTask;
}

namespace gsys {

/// The task that drives the rendering system.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with just the layout the decompiled callers need.
class SystemTask : public sead::TaskBase, public sead::hostio::Node {
public:
    static SystemTask* instance() { return sInstance; }

private:
    friend class uking::frm::RootTask;

    bool mIsCreated;                                            // 0xd8
    sead::SafeArray<sead::MethodTreeNode, 6> mMethodTreeNodes;  // 0xe0

    static SystemTask* sInstance;
};

}  // namespace gsys
