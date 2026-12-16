#pragma once

#include <container/seadSafeArray.h>
#include <framework/seadMethodTree.h>
#include <framework/seadTaskBase.h>
#include <hostio/seadHostIONode.h>

namespace uking::frm {
class RootTask;
}

namespace ksys::frm {
class MCMgr;
}

namespace gsys {

/// The task that drives the rendering system.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with just the layout the decompiled callers need.
class SystemTask : public sead::TaskBase, public sead::hostio::Node {
public:
    static SystemTask* instance() { return sInstance; }

    void setMCMgr(ksys::frm::MCMgr* mgr) { mMCMgr = mgr; }

private:
    friend class uking::frm::RootTask;

    bool mIsCreated;                                            // 0xd8
    sead::SafeArray<sead::MethodTreeNode, 6> mMethodTreeNodes;  // 0xe0
    // Members between the method tree nodes and the MCMgr pointer are not decompiled yet;
    // this padding is only here to reproduce the original layout so that mMCMgr is at 0x590.
    u8 _470[0x590 - 0x470];    // 0x470
    ksys::frm::MCMgr* mMCMgr;  // 0x590

    static SystemTask* sInstance;
};

}  // namespace gsys
