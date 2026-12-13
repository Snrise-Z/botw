#include "KingSystem/Resource/resUnitCallback.h"
#include "KingSystem/Resource/resUnit.h"

namespace ksys::res {

bool callHeapAdjust(void* unit) {
    return static_cast<ResourceUnit*>(unit)->adjustHeapAndArena_(nullptr);
}

void triggerPrepareLoadInvokerOnLoadingThread(TaskPostRunResult* result,
                                              const TaskPostRunContext& ctx) {
    static_cast<ResourceUnit*>(ctx.mUserData)->requestPrepareLoad(result, ctx);
}

void callUnitClearCache2(TaskPostRunResult* result, const TaskPostRunContext& ctx) {
    clearCacheAndDeleteUnit(static_cast<ResourceUnit*>(ctx.mUserData), result, ctx);
}

}  // namespace ksys::res
