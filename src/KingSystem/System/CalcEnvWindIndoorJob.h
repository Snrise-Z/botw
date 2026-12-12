#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

/// Job that updates the indoor environment wind.
class CalcEnvWindIndoorJob : public sead::Job {
public:
    ~CalcEnvWindIndoorJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcEnvWindIndoorJob, 0x18);

}  // namespace ksys
