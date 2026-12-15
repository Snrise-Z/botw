#pragma once

#include <Havok/Common/Base/hkBase.h>

/// Provides information about the hardware the game is running on.
class hkHardwareInfo {
public:
    /// Number of CPU cores that can be used to run jobs.
    static hkInt32 calcNumHardwareThreads();
};
