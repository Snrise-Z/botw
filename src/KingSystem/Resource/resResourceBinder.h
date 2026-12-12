#pragma once

namespace ksys::res {

/// Trampolines that bind the task interface (which only carries a void* userdata) to the matching
/// resource manager or ResourceUnit operation. They are used to fill in the resource manager's
/// unit task delegates. Only the names taken from the function list are kept as is.
class ResourceBinder {
public:
    /// ResourceUnit::readFilePathAndMakeHeapAndPrepareLoadIfArchive(unit, nullptr)
    static bool callReadFilePathAndMakeHeapAndMaybePrepareLoad(void* unit);
    /// ResourceUnit::prepareLoad(unit, nullptr)
    static bool callPrepareLoad(void* unit);
    /// ResourceUnit::e(unit); the target is still unnamed in the function list.
    static bool callE(void* unit);
    /// ResourceUnit::unload(unit)
    static bool callUnload(void* unit);
    /// ResourceUnit::clearCacheForSync(unit, false)
    static bool callClearCacheForSync(void* unit);
    /// ResourceUnit::clearCacheUnloadDestroyDev(unit)
    static bool callClearCacheUnloadDestroyDev(void* unit);
    /// ResourceMgrTask::instance()->deleteUnit(unit, false)
    static bool callDeleteUnit(void* unit);
};

}  // namespace ksys::res
