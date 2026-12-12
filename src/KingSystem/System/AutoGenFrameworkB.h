#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class AutoGenFrameworkB final : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(AutoGenFrameworkB)

public:
    AutoGenFrameworkB() = default;
};
KSYS_CHECK_SIZE_NX150(AutoGenFrameworkB, 0x28);

}  // namespace ksys
