#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskParameter.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::vlt {

/// Only the part needed by NodeMapBase<CameraMgrTask> for now; the rest of the task is added by
/// another pass.
class CameraMgrTask : public sead::CalculateTask {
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
};
KSYS_CHECK_SIZE_NX150(CameraMgrTask::Parameter, 0x10);

}  // namespace ksys::vlt
