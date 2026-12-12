#pragma once

namespace ksys::vlt {

/// Only the part needed by NodeMapBase<CameraMgrTask> for now; the rest of the task is added by
/// another pass.
class CameraMgrTask {
public:
    virtual ~CameraMgrTask();
};

}  // namespace ksys::vlt
