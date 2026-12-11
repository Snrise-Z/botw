#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Thread/TaskMgr.h"
#include "KingSystem/Utils/Thread/TaskThread.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Manages a low priority worker thread used by the UI subsystem.
class LowPrioThreadMgr {
    SEAD_SINGLETON_DISPOSER(LowPrioThreadMgr)

public:
    struct Request {
        ksys::TaskDelegate* delegate;
        void* user_data;
        ksys::TaskRemoveCallback* remove_callback;
        ksys::TaskPostRunCallback* post_callback;
        ksys::ManagedTaskHandle* handle;
        ksys::ManagedTask* task;
    };
    KSYS_CHECK_SIZE_NX150(Request, 0x30);

    LowPrioThreadMgr() = default;
    virtual ~LowPrioThreadMgr();

    void start(const sead::SafeString& name, sead::Heap* heap, s32 core_id, s32 priority);
    ksys::ManagedTaskHandle* submitRequest(const Request& request);
    void pause();
    void resume();
    void clearQueue();

private:
    static constexpr s32 cNumHandles = 100;

    ksys::TaskThread* mTaskThread{};                   // 0x28
    ksys::TaskMgr* mTaskMgr{};                         // 0x30
    ksys::ManagedTaskHandle* mHandles[cNumHandles]{};  // 0x38
};
KSYS_CHECK_SIZE_NX150(LowPrioThreadMgr, 0x358);

}  // namespace uking::ui
