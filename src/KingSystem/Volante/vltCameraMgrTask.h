#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskParameter.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Volante/vltNodeMap.h"

namespace uking::frm {
class RootTask;
}

namespace ksys::vlt {

/// Only the part needed by NodeMapBase<CameraMgrTask> for now; the rest of the task is added by
/// another pass.
class CameraMgrTask : public sead::CalculateTask, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(CameraMgrTask, sead::CalculateTask)

public:
    /// Parameter accepted by the CameraMgrTask factory.
    class Parameter : public sead::TaskParameter {
        SEAD_RTTI_OVERRIDE(Parameter, sead::TaskParameter)

    public:
        Parameter();
        virtual ~Parameter() = default;

        s32 _8;  // 0x08
    };

    ~CameraMgrTask() override;

    static void setInstance_(sead::TaskBase* task);

    static CameraMgrTask* instance() { return sInstance; }

private:
    friend class uking::frm::RootTask;

    bool mIsCreated;                    // 0x170
    NodeMap<CameraMgrTask> mCameraMap;  // 0x178

    static CameraMgrTask* sInstance;
};
KSYS_CHECK_SIZE_NX150(CameraMgrTask::Parameter, 0x10);

}  // namespace ksys::vlt
