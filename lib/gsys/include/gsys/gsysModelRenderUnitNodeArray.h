#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Array of the render unit nodes of a model.
///
/// The real class still has to be decompiled, so only its size and the
/// constructor/destructor the decompiled callers need are declared here.
class ModelRenderUnitNodeArray {
public:
    ModelRenderUnitNodeArray();
    ~ModelRenderUnitNodeArray();

private:
    u8 _00[0x18];
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNodeArray, 0x18);

}  // namespace gsys
