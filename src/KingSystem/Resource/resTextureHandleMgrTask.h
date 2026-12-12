#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Thread/ManagedTask.h"
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

class TextureHandleMgrTask;

/// Request parameters for a texture handle manager task.
class TextureHandleMgrTaskData : public ksys::TaskData {
    SEAD_RTTI_OVERRIDE(TextureHandleMgrTaskData, TaskData)
public:
    u32 mFlags = 0;        // 0x08
    u8 _0c = 0;            // 0x0c
    u64 _10 = 0;           // 0x10
    u64 _18 = 0;           // 0x18
    u64 _20 = 0;           // 0x20
    sead::SafeString _28;  // 0x28
    u32 _38 = 0;           // 0x38
    sead::SafeString _40;  // 0x40
    u32 _50 = 0;           // 0x50
    u64 _58 = 0;           // 0x58
    u64 _60 = 0;           // 0x60
    u32 _68 = 0;           // 0x68
    sead::SafeString _70;  // 0x70
};
KSYS_CHECK_SIZE_NX150(TextureHandleMgrTaskData, 0x80);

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
