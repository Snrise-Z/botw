#pragma once

namespace sead {

/// Configuration of the CPU/GPU performance mode. The real class lives in Nintendo's sead
/// library, which is not part of this repository.
class PerformanceMgrNx {
public:
    static void printPerformanceForConfiguration_(int configuration);
    static void setCPUPerformance1122MHz();
};

}  // namespace sead
