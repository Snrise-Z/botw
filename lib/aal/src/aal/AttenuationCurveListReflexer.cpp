#include "aal/AttenuationCurveListReflexer.h"

#include "aal/AttenuationMgr.h"
#include "aal/Curve.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler proves that the located component is non-null on the search's
// match path and folds away the redundant check, and it assigns the loop's start and end
// pointers to different registers; the logic is identical.
void AttenuationCurveListReflexer::debugDestroy_(const sead::SafeStringBase<char>& name) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    Curve* found = nullptr;
    auto it = mgr->getCurveList().begin();
    const auto end = mgr->getCurveList().end();
    for (; it != end; ++it) {
        if (it->getObjName() == name) {
            found = &*it;
            break;
        }
    }

    if (found) {
        mgr->removeCurveInner_(found);

        // Refresh the debug reflexer's view of the list.
        AttenuationCurveListReflexer* reflexer = mgr->mCurveListReflexer;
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
