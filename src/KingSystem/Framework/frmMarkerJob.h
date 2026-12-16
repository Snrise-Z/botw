#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that marks a point in the calculation pipeline without doing any work.
/// NOTE: The deleting destructor and invoke() are implemented by the follow-up task that
/// decompiles the job functions at the original addresses around 0xdcdd08.
class MarkerJob : public sead::Job {
public:
    ~MarkerJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(MarkerJob, 0x18);

}  // namespace ksys::frm
