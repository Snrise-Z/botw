#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"

#include "KingSystem/ActorSystem/Reaction/actReactionContactHandler.h"
#include "KingSystem/ActorSystem/Reaction/actReactionPhysPtrArray.h"
#include "KingSystem/ActorSystem/Reaction/actReactionSLinkEmitter.h"
#include "KingSystem/Physics/System/physLayerContactPointInfo.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::reaction {

ReactionMgr::ReactionMgr() {
    mFlags |= 0x258;
}

// NON_MATCHING: the load of mSLinkEmitter is scheduled before the store that clears
// mContactHandler; the executed operations and control flow are identical (scheduling only).
ReactionMgr::~ReactionMgr() {
    if (mFieldContactPointInfo) {
        phys::LayerContactPointInfo::free(mFieldContactPointInfo);
        mFieldContactPointInfo = nullptr;
    }

    if (mHitContactPointInfo) {
        phys::LayerContactPointInfo::free(mHitContactPointInfo);
        mHitContactPointInfo = nullptr;
    }

    if (mPhysPtrArray) {
        ReactionPhysPtrArray::destroy(mPhysPtrArray);
        mPhysPtrArray = nullptr;
    }

    ksys::util::safeDelete(mContactHandler);
    ksys::util::safeDelete(mSLinkEmitter);
}

SEAD_SINGLETON_DISPOSER_IMPL(ReactionMgr)

}  // namespace ksys::reaction
