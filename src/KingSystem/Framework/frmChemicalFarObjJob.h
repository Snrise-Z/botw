#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that updates the far chemical objects of the world.
class ChemicalFarObjJob : public sead::Job {
public:
    ~ChemicalFarObjJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObjJob, 0x18);

}  // namespace ksys::frm
