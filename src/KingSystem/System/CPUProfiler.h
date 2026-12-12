#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class CPUProfiler {
    SEAD_SINGLETON_DISPOSER(CPUProfiler)
    CPUProfiler() = default;
};
KSYS_CHECK_SIZE_NX150(CPUProfiler, 0x20);

}  // namespace ksys
