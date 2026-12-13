#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Holds the render context used while a model scene is drawn.
///
/// The real class still has to be decompiled, so only its size and the
/// constructor/destructor the decompiled callers need are declared here.
class ModelRenderContext {
public:
    ModelRenderContext();
    ~ModelRenderContext();

private:
    u8 _00[0x388];
};
KSYS_CHECK_SIZE_NX150(ModelRenderContext, 0x388);

}  // namespace gsys
