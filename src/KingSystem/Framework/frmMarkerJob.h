#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that marks a point in the calculation pipeline without doing any work.
class MarkerJob : public sead::Job {
public:
    ~MarkerJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(MarkerJob, 0x18);

}  // namespace ksys::frm
