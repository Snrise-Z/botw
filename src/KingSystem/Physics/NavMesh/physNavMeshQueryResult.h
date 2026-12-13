#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// The asynchronous result of a nav mesh query. The queries themselves are still undecompiled, so
/// only the interface used by callers is modelled.
class NavMeshQueryResult {
public:
    /// Returns whether the query completed and produced a result.
    bool isValid() const;
    ~NavMeshQueryResult();

private:
    void* _0{};   // 0x0
    s32 _8;       // 0x8
    u8 _c[0x4];   // 0xc
    void* _10{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryResult, 0x18);

}  // namespace ksys::phys
