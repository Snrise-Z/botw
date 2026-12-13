#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>
#include <framework/seadTaskParameter.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Volante/vltNodeMap.h"

namespace uking::frm {
class RootTask;
}

namespace ksys::vlt {

/// Task that manages the Volante cameras.
class CameraMgrTask : public sead::CalculateTask, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(CameraMgrTask, sead::CalculateTask)

    SEAD_TASK_SINGLETON(CameraMgrTask)

public:
    /// Parameter accepted by the CameraMgrTask factory.
    class Parameter : public sead::TaskParameter {
        SEAD_RTTI_OVERRIDE(Parameter, sead::TaskParameter)

    public:
        Parameter();
        virtual ~Parameter() = default;

        s32 mCameraCount;  // 0x08
    };

    explicit CameraMgrTask(const sead::TaskConstructArg& arg);
    ~CameraMgrTask() override;

private:
    friend class uking::frm::RootTask;

    NodeMap<CameraMgrTask> mNodeMap;  // 0x178
};
KSYS_CHECK_SIZE_NX150(CameraMgrTask::Parameter, 0x10);
KSYS_CHECK_SIZE_NX150(CameraMgrTask, 0x208);

}  // namespace ksys::vlt
