#pragma once

#include <atomic>
#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A non-recursive spin lock that protects a small amount of data shared between an actor and
/// the message receiver that reads it.
class SpinLock {
public:
    void lock() {
        while (mValue.load() == 1) {
        }
        while (!mValue.compareExchange(0, 1)) {
        }
    }

    void unlock() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        while (!mValue.compareExchange(1, 0)) {
        }
    }

private:
    /* 0x0 */ sead::Atomic<s32> mValue = 0;
};
KSYS_CHECK_SIZE_NX150(SpinLock, 0x04);

}  // namespace uking::act
