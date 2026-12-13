#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Thread/ManagedTask.h"
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

class MemoryTaskData : public TaskData {
    SEAD_RTTI_OVERRIDE(MemoryTaskData, TaskData)
public:
    virtual ~MemoryTaskData() = default;

    /// Whether the caches of the matching arenas are cleared even while they are still in use.
    bool mDeleteImmediately = false;
    /// Number of cache entries to clear; -1 clears every entry.
    s32 mCount = -1;
    /// Only arenas whose heap has this name are cleared; empty means every arena.
    sead::FixedSafeString<128> mHeapName;
};
KSYS_CHECK_SIZE_NX150(MemoryTaskData, 0xa8);

class MemoryTask : public ManagedTask {
    SEAD_RTTI_OVERRIDE(MemoryTask, ManagedTask)
public:
    explicit MemoryTask(sead::Heap* heap);
    ~MemoryTask() override { ; }

private:
    void onRun_() override;
    void prepareImpl_(TaskRequest* req) override;
    void preRemoveImpl_() override;

    void setUserData() { ManagedTask::setUserData(&mData); }

    MemoryTaskData mData;
};
KSYS_CHECK_SIZE_NX150(MemoryTask, 0x168);

class MemoryTaskRequest : public TaskRequest {
    SEAD_RTTI_OVERRIDE(MemoryTaskRequest, TaskRequest)
public:
    MemoryTaskRequest() = default;

    bool mDeleteImmediately = false;
    s32 mCount = -1;
    sead::SafeString mHeapName;
};
KSYS_CHECK_SIZE_NX150(MemoryTaskRequest, 0x68);

/// Task callbacks that operate on the ResourceUnit passed as task user data.
/// These symbols come from the function list; they are still undecompiled.
namespace memory {

/// Unloads the unit's resource.
void unload(TaskPostRunResult* result, const TaskPostRunContext& ctx);

/// Clears the unit's cache and deletes it once the resource has been unloaded.
void clearCacheAndDeleteUnitAndUnload(TaskPostRunResult* result, const TaskPostRunContext& ctx);

/// Clears the unit's cache.
void clearCache(TaskPostRunResult* result, const TaskPostRunContext& ctx);

}  // namespace memory

}  // namespace ksys::res
