#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// The shared model resources (uniform block declarations, naming helpers, ...).
///
/// Only the parts needed by the decompiled gsys::ModelDrawObj code are modelled so far.
class ModelSharedResource : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelSharedResource)

public:
    virtual ~ModelSharedResource();

    agl::UniformBlock mBlock0;  // 0x028
    agl::UniformBlock mBlock1;  // 0x0a0
    agl::UniformBlock mBlock2;  // 0x118
    /// The uniform block that holds the per-instance data of the model draw objects.
    agl::UniformBlock mInstanceUBO;  // 0x190
    agl::UniformBlock mBlock4;       // 0x208
};

KSYS_CHECK_SIZE_NX150(ModelSharedResource, 0x280);

}  // namespace gsys
