#pragma once

#include <framework/seadCalculateTask.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Volante/vltNodeMap.h"

namespace gsys {
class Layer3D;
}  // namespace gsys

namespace uking::frm {
class RootTask;
}

namespace ksys::vlt {

class LayerHandle;

/// Task that manages the Volante layers.
class LayerMgrTask : public sead::CalculateTask {
    SEAD_RTTI_OVERRIDE(LayerMgrTask, sead::CalculateTask)

public:
    static LayerMgrTask* instance() { return sInstance; }
    static void setInstance(sead::TaskBase* task);
    static void deleteInstance();

    explicit LayerMgrTask(const sead::TaskConstructArg& arg);
    ~LayerMgrTask() override;

    /// Looks a layer up by name and returns its 3D layer. Not decompiled yet.
    gsys::Layer3D* findLayer3D(const sead::SafeString& name);

private:
    friend class uking::frm::RootTask;

    /// Clears the registered instance when the disposer member is destroyed.
    struct InstancePtrClearer {
        ~InstancePtrClearer() {
            if (mClearOnDestruction)
                LayerMgrTask::sInstance = nullptr;
        }

        bool mClearOnDestruction = false;
    };

    InstancePtrClearer mInstancePtrClearer;                                              // 0x168
    NodeMap<LayerHandle> mNodeMap;                                                       // 0x170
    sead::Delegate1R<LayerMgrTask, const sead::SafeString&, gsys::Layer3D*> mFindLayer;  // 0x200

    static LayerMgrTask* sInstance;
};
KSYS_CHECK_SIZE_NX150(LayerMgrTask, 0x220);

}  // namespace ksys::vlt
