#pragma once

#include "aal/AuxBusDataSerialCtrl.h"

namespace aal {

/// Base class for I3DL2/Onsen FX objects.
class FxBase : public AuxBusDataSerialCtrl {
public:
    SEAD_RTTI_OVERRIDE(FxBase, AuxBusDataSerialCtrl)
};
static_assert(sizeof(FxBase) == 0x88, "aal::FxBase size mismatch");

}  // namespace aal
