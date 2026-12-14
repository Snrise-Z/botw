#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadObjArray.h>
#include <framework/seadTaskParameter.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

struct RootTaskParam : public sead::TaskParameter {
    SEAD_RTTI_OVERRIDE(RootTaskParam, sead::TaskParameter)
public:
    using ThreadIdArray = sead::FixedObjArray<u32, 4>;

    RootTaskParam();

    bool _8 = true;
    /// Copies into ResourceMgrTask::Flag::BootFlag in ResourceMgrTask::prepare().
    bool boot_flag = false;
    bool _a = true;
    void* root_data1 = nullptr;
    void* root_data2 = nullptr;
    sead::SafeString app_name;
    sead::SafeString _30;
    sead::FixedObjArray<u32, 4> thread_ids;
    sead::Buffer<sead::SafeString> res_extensions1;
    sead::Buffer<sead::SafeString> res_extensions2;
    bool use_game_task_thread = false;  // 0xc0
    u8 _c1 = 0;
    u8 _c2 = 0;
    s32 _c4 = -1;
    u32 resource_arena_size_l = 0;
    u32 resource_arena_size_s = 0;
    u32 heap_size = 0;
    u32 main_heap_size_extra = 0;
    u32 mip0_heap_size = 0;
    /// Cache index the resource manager falls back to for paths whose extension is unknown.
    u32 default_cache_idx = 0;
};
KSYS_CHECK_SIZE_NX150(RootTaskParam::ThreadIdArray, 0x60);
KSYS_CHECK_SIZE_NX150(RootTaskParam, 0xe0);

}  // namespace ksys::frm
