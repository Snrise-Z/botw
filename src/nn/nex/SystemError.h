#pragma once

#include <nn/types.h>

namespace nn::nex {

/// Reports fatal errors detected by the NEX library itself.
class SystemError {
public:
    /// Signals an internal error with the source location it was detected at, its error code and
    /// one extra value.
    static void SignalError(const char* file, u32 line, u32 errorCode, u32 info);
};

}  // namespace nn::nex
