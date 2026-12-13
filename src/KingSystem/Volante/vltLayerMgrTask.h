#pragma once

#include <framework/seadCalculateTask.h>
#include "KingSystem/Volante/vltNodeMap.h"

namespace sead {
class TaskBase;
}

namespace uking::frm {
class RootTask;
}

namespace ksys::vlt {

/// Task that manages the Volante layers. Only the part used by the root task is modelled here.
class LayerMgrTask : public sead::CalculateTask {
    SEAD_RTTI_OVERRIDE(LayerMgrTask, sead::CalculateTask)

public:
    static void setInstance(sead::TaskBase* task);

    static LayerMgrTask* instance() { return sInstance; }

private:
    friend class uking::frm::RootTask;

    bool mIsCreated;                 // 0x168
    NodeMap<LayerHandle> mLayerMap;  // 0x170

    static LayerMgrTask* sInstance;
};

}  // namespace ksys::vlt
