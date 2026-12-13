#pragma once

#include <framework/seadCalculateTask.h>
namespace sead {
class TaskBase;
}
namespace ksys::vlt {

/// Task that manages the Volante layers. Only the part used by the root task is modelled here.
class LayerMgrTask : public sead::CalculateTask {
    SEAD_RTTI_OVERRIDE(LayerMgrTask, sead::CalculateTask)

public:
    static void setInstance(sead::TaskBase* task);
};

}  // namespace ksys::vlt
