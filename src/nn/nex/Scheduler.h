#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Dispatches the jobs that are queued on a NEX worker thread.
class Scheduler : public RootObject {
public:
    ~Scheduler() override;

    /// Returns the scheduler that dispatches the jobs of the online core instance.
    static Scheduler* GetInstance();

    /// Dispatches the jobs that are ready, waiting for the dispatched jobs for up to `timeout`
    /// milli-seconds unless it is -1. `flags` is a bit mask that selects how the call waits.
    bool Dispatch(u32 timeout, u32 flags);
};

}  // namespace nn::nex
