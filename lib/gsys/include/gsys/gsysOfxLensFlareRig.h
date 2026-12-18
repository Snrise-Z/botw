#pragma once

#include <environment/aglEnvObj.h>

#include "gsys/gsysOfxLargeLensFlareImpl.h"
#include "gsys/gsysOfxLargeLensFlareRig.h"
#include "gsys/gsysOfxLensFlareImpl.h"

namespace gsys {

// TODO
class OfxLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

}  // namespace gsys
