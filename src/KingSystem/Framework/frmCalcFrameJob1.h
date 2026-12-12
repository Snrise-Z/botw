#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that runs a set of frame calculation steps.
class CalcFrameJob1 : public sead::Job {
public:
    ~CalcFrameJob1() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcFrameJob1, 0x18);

}  // namespace ksys::frm
