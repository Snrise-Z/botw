#pragma once

#include <mc/seadJob.h>

namespace ksys::frm {

class LODJob : public sead::Job {
public:
    void invoke() override;
};

}  // namespace ksys::frm
