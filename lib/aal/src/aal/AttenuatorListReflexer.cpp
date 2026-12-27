#include "aal/AttenuatorListReflexer.h"

#include "aal/AttenuationMgr.h"
#include "aal/Attenuator.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

static void updateAttenuatorHashTable(AttenuationMgr* mgr) {
    if (mgr->mAttenuatorHashTable.isBufferReady()) {
        mgr->mAttenuatorHashTable.freeBuffer();
        mgr->createAttenuatorHashTable(System::instance()->getHeap());
    }
}

void AttenuatorListReflexer::debugCreate_(const sead::SafeStringBase<char>& name) {
    auto* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr || name.isEmpty() || mgr->findAttenuator(name))
        return;

    auto* attenuator = Attenuator::create(name, System::instance()->getHeap());
    if (!attenuator)
        return;

    mgr->mAttenuatorList.pushBack(attenuator);
    if (mgr->mAttenuatorListReflexer)
        mgr->mAttenuatorListReflexer->refresh();
    updateAttenuatorHashTable(mgr);
}

void AttenuatorListReflexer::debugDestroy_(const sead::SafeStringBase<char>& name) {
    auto* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    auto* attenuator = mgr->findAttenuator(name);
    if (!attenuator)
        return;

    mgr->mAttenuatorList.erase(attenuator);
    if (mgr->mAttenuatorListReflexer)
        mgr->mAttenuatorListReflexer->refresh();
    attenuator->destroy();
    updateAttenuatorHashTable(mgr);
}

}  // namespace aal
