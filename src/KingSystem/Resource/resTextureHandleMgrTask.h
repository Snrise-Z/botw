#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Resource/resTextureHandleMgrTaskData.h"
#include "KingSystem/Utils/Thread/ManagedTask.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

class TextureHandleMgrTask : public ksys::ManagedTask {
    SEAD_RTTI_OVERRIDE(TextureHandleMgrTask, ManagedTask)
public:
    explicit TextureHandleMgrTask(sead::Heap* heap);
    ~TextureHandleMgrTask() override;

private:
    TextureHandleMgrTaskData mData;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(TextureHandleMgrTask, 0x140);

}  // namespace ksys::res
