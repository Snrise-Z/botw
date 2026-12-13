#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Polymorphic object embedded in Manager at 0x1d188 (whose only virtual is its destructor).
class ManagerResource {
public:
    virtual ~ManagerResource() = default;
};
KSYS_CHECK_SIZE_NX150(ManagerResource, 0x8);

}  // namespace ksys::evt
