#pragma once

#include "KingSystem/Utils/Thread/Task.h"

namespace ksys::res {

class ResourceUnit;

/// Task entry points for ResourceUnit operations. They are the free-function counterparts of the
/// unit's task delegates: the unit is passed through the task's user data.
/// These symbols come from the function list; they are still undecompiled.

/// Adjusts the heap and arena of the unit passed as user data.
bool callHeapAdjust(void* unit);

/// Starts the unit's prepare load on the loading thread.
void triggerPrepareLoadInvokerOnLoadingThread(TaskPostRunResult* result,
                                              const TaskPostRunContext& ctx);

/// Clears the unit's cache once its removal task has run.
void callUnitClearCache2(TaskPostRunResult* result, const TaskPostRunContext& ctx);

/// Submits the cache-clearing task for the unit, or deletes the unit if it no longer needs its
/// cache. Used as the post-run callback of the unit's cache-clearing task.
void clearCacheAndDeleteUnit(ResourceUnit* unit, TaskPostRunResult* result,
                             const TaskPostRunContext& ctx);

}  // namespace ksys::res
