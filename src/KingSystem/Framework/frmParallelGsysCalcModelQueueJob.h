#pragma once

#include <mc/seadJob.h>

namespace ksys::frm {

class ParallelGsysCalcModelQueueJob : public sead::Job {
public:
    ~ParallelGsysCalcModelQueueJob() override;
    void invoke() override;
};

}  // namespace ksys::frm
