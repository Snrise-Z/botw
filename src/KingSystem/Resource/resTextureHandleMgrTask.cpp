#include "KingSystem/Resource/resTextureHandleMgrTask.h"

namespace ksys::res {

// NON_MATCHING: the independent stores of the inlined TextureHandleMgrTaskData
// construction are scheduled in a different order; same values.
TextureHandleMgrTask::TextureHandleMgrTask(sead::Heap* heap) : ManagedTask(heap) {}

// The explicit member destructor call keeps this destructor non-trivial so the compiler
// emits the vtable store, matching the original; the member destructor itself is trivial.
TextureHandleMgrTask::~TextureHandleMgrTask() {
    mData.~TextureHandleMgrTaskData();
}

}  // namespace ksys::res
