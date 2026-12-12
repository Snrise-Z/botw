#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class AutoGenFrameworkA final : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(AutoGenFrameworkA)

    AutoGenFrameworkA() = default;
    ~AutoGenFrameworkA() = default;
};
KSYS_CHECK_SIZE_NX150(AutoGenFrameworkA, 0x28);

}  // namespace ksys
