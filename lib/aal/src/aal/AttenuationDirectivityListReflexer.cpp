#include "aal/AttenuationDirectivityListReflexer.h"

#include <new>

#include "aal/AttenuationDirectivity.h"
#include "aal/AttenuationMgr.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler proves that the located component is non-null on the search's
// match path and folds away the redundant check, and it assigns the loop's start and end
// pointers to different registers; the logic is identical.
void AttenuationDirectivityListReflexer::debugCreate_(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    if (name.isEmpty())
        return;

    AttenuationDirectivity* found = nullptr;
    auto it = mgr->getDirectivityList().begin();
    const auto end = mgr->getDirectivityList().end();
    for (; it != end; ++it) {
        if (it->getObjName() == name) {
            found = &*it;
            break;
        }
    }
    if (found)
        return;

    AttenuationDirectivity* directivity =
        new (System::instance()->getHeap(), std::nothrow) AttenuationDirectivity(name);
    if (directivity) {
        mgr->addAttenuationDirectivityInner_(directivity);

        // Refresh the debug reflexer's view of the list.
        AttenuationDirectivityListReflexer* reflexer = mgr->mDirectivityListReflexer;
        if (reflexer && reflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto entry = reflexer->mList->begin(); entry != reflexer->mList->end();
                     ++entry) {
                    static_cast<void>(*entry);
                }
            }
        }
    }
}

// NON_MATCHING: the compiler proves that the located component is non-null on the search's
// match path and folds away the redundant check, and it assigns the loop's start and end
// pointers to different registers; the logic is identical.
void AttenuationDirectivityListReflexer::debugDestroy_(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    AttenuationDirectivity* found = nullptr;
    auto it = mgr->getDirectivityList().begin();
    const auto end = mgr->getDirectivityList().end();
    for (; it != end; ++it) {
        if (it->getObjName() == name) {
            found = &*it;
            break;
        }
    }

    if (found) {
        mgr->removeAttenuationDirectivityInner_(found);

        // Refresh the debug reflexer's view of the list.
        AttenuationDirectivityListReflexer* reflexer = mgr->mDirectivityListReflexer;
        if (reflexer && reflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto entry = reflexer->mList->begin(); entry != reflexer->mList->end();
                     ++entry) {
                    static_cast<void>(*entry);
                }
            }
        }

        delete found;
    }
}

}  // namespace aal
