#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

/// Job that updates the placement manager.
class CalcPlacementMgrJob1 : public sead::Job {
public:
    ~CalcPlacementMgrJob1() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcPlacementMgrJob1, 0x18);

}  // namespace ksys
