#pragma once

#include <nn/nex/CriticalSection.h>
#include <nn/nex/InstanceTable.h>
#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Dispatches the jobs that are queued on a NEX worker thread.
class Scheduler : public RootObject {
public:
    ~Scheduler() override;

    /// Returns the scheduler that the online core registered, or nullptr when it has none.
    static Scheduler* getInstance() { return InstanceTable::s_Instance.GetInstance<Scheduler>(3); }

    /// Dispatches the jobs that are ready, waiting for the dispatched jobs for up to `timeout`
    /// milli-seconds unless it is -1. `flags` is a bit mask that selects how the call waits.
    bool Dispatch(u32 timeout, u32 flags);

    /// The section that protects the jobs that the scheduler dispatches.
    CriticalSection& getCriticalSection() { return mCriticalSection; }

private:
    u8 _08[0x70];
    CriticalSection mCriticalSection;  // 0x78
    u8 _c0[0x110];
};

}  // namespace nn::nex
