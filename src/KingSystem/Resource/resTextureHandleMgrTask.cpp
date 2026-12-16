#include "KingSystem/Resource/resTextureHandleMgrTask.h"

namespace ksys::res {

// NON_MATCHING: the independent stores of the inlined TextureHandleMgrTaskData
// construction are scheduled in a different order.
TextureHandleMgrTask::TextureHandleMgrTask(sead::Heap* heap) : ManagedTask(heap) {}

}  // namespace ksys::res
