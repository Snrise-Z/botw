#pragma once

#include <mc/seadJob.h>

namespace ksys::frm {

/// Job that updates the view and the sound manager.
class CalcView1Job : public sead::Job {
public:
    void invoke() override;
};

}  // namespace ksys::frm
