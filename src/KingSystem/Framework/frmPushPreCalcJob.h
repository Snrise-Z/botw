#pragma once

#include <mc/seadJob.h>
#include "KingSystem/ActorSystem/actBaseProcJob.h"

namespace ksys::frm {

class PushPreCalcJob : public sead::Job {
public:
    ~PushPreCalcJob() override;
    void invoke() override;

private:
    ksys::act::JobType mJobType;
};

}  // namespace ksys::frm
