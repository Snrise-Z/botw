#include "KingSystem/System/CalcPlacementMgrJob1.h"

#include "KingSystem/ksys.h"

namespace ksys {

CalcPlacementMgrJob1::~CalcPlacementMgrJob1() = default;

void CalcPlacementMgrJob1::invoke() {
    CalcPlacementMgr();
}

}  // namespace ksys
