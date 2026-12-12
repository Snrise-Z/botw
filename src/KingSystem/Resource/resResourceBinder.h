#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/Task.h"

namespace ksys::res {

class ResourceBinder {
public:
    static bool callReadFilePathAndMakeHeapAndMaybePrepareLoad(void* unit);
    static bool callPrepareLoad(void* unit);
    static bool callE(void* unit);
    static bool g(void* unit);
    static bool callH(void* unit);
    static bool callClearCacheUnloadDestroyDev(void* unit);
    static bool callResMgrTaskN(void* unit);
};

void triggerPrepareLoadInvokerOnLoadingThread(TaskPostRunResult* result,
                                              const TaskPostRunContext& ctx);
bool callHeapAdjust(void* unit);
void callUnitClearCache2(TaskPostRunResult* result, const TaskPostRunContext& ctx);

namespace memory {
void unload(TaskPostRunResult* result, const TaskPostRunContext& ctx);
void clearCacheAndDeleteUnitAndUnload(TaskPostRunResult* result, const TaskPostRunContext& ctx);
void clearCache(TaskPostRunResult* result, const TaskPostRunContext& ctx);
}  // namespace memory

}  // namespace ksys::res
