#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"

#include "KingSystem/ActorSystem/Reaction/actReactionContactHandler.h"
#include "KingSystem/ActorSystem/Reaction/actReactionPhysPtrArray.h"
#include "KingSystem/ActorSystem/Reaction/actReactionSLinkEmitter.h"
#include "KingSystem/Physics/System/physLayerContactPointInfo.h"

namespace ksys::reaction {

ReactionMgr::ReactionMgr() {
    mFlags |= 0x258;
}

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

    if (mContactHandler) {
        delete mContactHandler;
        mContactHandler = nullptr;
    }

    if (mSLinkEmitter) {
        delete mSLinkEmitter;
        mSLinkEmitter = nullptr;
    }
}

SEAD_SINGLETON_DISPOSER_IMPL(ReactionMgr)

}  // namespace ksys::reaction
