#include "aal/AttenuationCullingListReflexer.h"

#include <new>

#include "aal/AttenuationCulling.h"
#include "aal/AttenuationMgr.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler proves that the located component is non-null on the search's
// match path and folds away the redundant check, and it assigns the loop's start and end
// pointers to different registers; the logic is identical.
void AttenuationCullingListReflexer::debugCreate_(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    if (name.isEmpty())
        return;

    AttenuationCulling* found = nullptr;
    auto it = mgr->getCullingList().begin();
    const auto end = mgr->getCullingList().end();
    for (; it != end; ++it) {
        if (it->getObjName() == name) {
            found = &*it;
            break;
        }
    }
    if (found)
        return;

    AttenuationCulling* culling =
        new (System::instance()->getHeap(), std::nothrow) AttenuationCulling(name);
    if (culling) {
        mgr->addAttenuationCullingInner_(culling);

        // Refresh the debug reflexer's view of the list.
        AttenuationCullingListReflexer* reflexer = mgr->mCullingListReflexer;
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
void AttenuationCullingListReflexer::debugDestroy_(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    AttenuationCulling* found = nullptr;
    auto it = mgr->getCullingList().begin();
    const auto end = mgr->getCullingList().end();
    for (; it != end; ++it) {
        if (it->getObjName() == name) {
            found = &*it;
            break;
        }
    }

    if (found) {
        mgr->removeAttenuationCullingInner_(found);

        // Refresh the debug reflexer's view of the list.
        AttenuationCullingListReflexer* reflexer = mgr->mCullingListReflexer;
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
