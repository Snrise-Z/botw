#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Queues the model render units that are drawn for a frame.
///
/// The real class still has to be decompiled, so only its size and the
/// constructor/destructor the decompiled callers need are declared here.
class ModelRenderQueue {
public:
    ModelRenderQueue();
    ~ModelRenderQueue();

private:
    u8 _00[0x40];
};
KSYS_CHECK_SIZE_NX150(ModelRenderQueue, 0x40);

}  // namespace gsys
