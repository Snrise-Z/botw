#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that releases the texture handles held by one texture handle unit.
/// NOTE: The deleting destructor and invoke() are implemented by the follow-up task that
/// decompiles the job functions at the original addresses around 0xdcdd30.
class ClearUnitHandlesJob : public sead::Job {
public:
    ~ClearUnitHandlesJob() override;
    void invoke() override;

    res::TextureHandleMgr::Unit* mUnit;  // 0x18
};
KSYS_CHECK_SIZE_NX150(ClearUnitHandlesJob, 0x20);

}  // namespace ksys::frm
