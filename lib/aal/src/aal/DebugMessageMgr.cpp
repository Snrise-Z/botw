#include "aal/DebugMessageMgr.h"

#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: register allocation and block ordering differ and the floating-point comparison is
// encoded with an equivalent alternative condition; the logic is otherwise identical.
void DebugMessageMgr::calc() {
    mCriticalSection.lock();

    for (auto it = mList.begin(); it != mList.end();) {
        Entry* entry = &*it;
        ++it;

        if (entry->mTimer <= 0.0f)
            continue;

        entry->mTimer -= SystemAccessor::getSettings()->getFrameDelta();
        if (entry->mTimer <= 0.0f)
            mList.erase(entry);
    }

    ++mFrameCount;
    mCriticalSection.unlock();
}

}  // namespace aal
