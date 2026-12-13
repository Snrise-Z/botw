#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// One draw object that is bound to a gsys::Model.
class ModelDrawObj {
public:
    /// Releases the per-object buffers that were allocated for the draw object.
    static void freeBuffer(ModelDrawObj* object, int buffer_size);
};

}  // namespace gsys
