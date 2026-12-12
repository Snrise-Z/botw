#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that updates the view/render state and the sound manager.
class CalcView1Job : public sead::Job {
public:
    ~CalcView1Job() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcView1Job, 0x18);

}  // namespace ksys::frm
