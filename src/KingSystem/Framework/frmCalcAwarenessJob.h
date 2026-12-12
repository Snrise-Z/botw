#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that updates the awareness system.
class CalcAwarenessJob : public sead::Job {
public:
    ~CalcAwarenessJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcAwarenessJob, 0x18);

}  // namespace ksys::frm
