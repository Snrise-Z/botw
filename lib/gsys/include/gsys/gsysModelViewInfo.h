#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Per-view information used by the model draw objects (LOD state, ...).
///
/// Only the constructor and the size are needed by the decompiled gsys::ModelDrawObj code so far.
class ModelViewInfo {
public:
    ModelViewInfo();

private:
    u8 _00[0x20];
};

KSYS_CHECK_SIZE_NX150(ModelViewInfo, 0x20);

}  // namespace gsys
