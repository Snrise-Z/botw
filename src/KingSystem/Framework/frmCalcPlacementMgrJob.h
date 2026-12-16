#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that updates the placement manager from a worker thread.
class CalcPlacementMgrJob : public sead::Job {
public:
    ~CalcPlacementMgrJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcPlacementMgrJob, 0x18);

}  // namespace ksys::frm
