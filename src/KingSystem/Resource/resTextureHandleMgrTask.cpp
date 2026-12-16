#include "KingSystem/Resource/resTextureHandleMgrTask.h"

namespace ksys::res {

TextureHandleMgrTask::TextureHandleMgrTask(sead::Heap* heap) : ManagedTask(heap) {}

// The explicit member destructor call keeps this destructor non-trivial so the compiler
// emits the vtable store, matching the original; the member destructor itself is trivial.
TextureHandleMgrTask::~TextureHandleMgrTask() {
    mData.~TextureHandleMgrTaskData();
}

}  // namespace ksys::res
