#pragma once

#include <environment/aglEnvObj.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRigRttiBase.h"
#include "gsys/gsysOfxLensFlareRig.h"
#include "gsys/gsysOfxRig.h"

namespace gsys {

class OfxLargeLensFlareRig : public OfxRig<OfxLargeLensFlareImpl> {
public:
    SEAD_RTTI_OVERRIDE(OfxLargeLensFlareRig, ModelRigRttiBase)

    static const agl::env::TypeInfo* sTypeInfo;
};
KSYS_CHECK_SIZE_NX150(OfxLargeLensFlareRig, 0x2f0);

}  // namespace gsys
