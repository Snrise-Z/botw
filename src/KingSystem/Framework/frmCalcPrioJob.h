#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that marks the point at which the player-before/player-after calculation
/// priorities have been reached.
class CalcPrioJob : public sead::Job {
public:
    ~CalcPrioJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcPrioJob, 0x18);

}  // namespace ksys::frm
