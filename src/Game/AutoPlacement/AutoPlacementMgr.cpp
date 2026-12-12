#include "Game/AutoPlacement/AutoPlacementMgr.h"

#include "Game/AutoPlacement/AutoPlacement.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(AutoPlacementMgr)

void AutoPlacementMgr::HeldActor::onActorEvent(ksys::act::Actor* actor, s32 event) {
    if (event != 1) {
        if (event != 0)
            return;

        if (mActor != actor) {
            sead::FixedSafeString<1024> name;
            if (mActor)
                name.format("保持 %p:%s    ", mActor, mActor->getName().cstr());
            else
                name.format("保持 なし    ");
        }

        if (mPlacement && mPlacement->mNearFlag != 0xFF && mPlacement->_14 == mPlacementId) {
            if (actor && actor->isAlive())
                mPlacement->mGroups[mGroupIdx]._80.fetchSub(1);
            else
                mPlacement->mGroups[mGroupIdx]._24++;
        }

        mActor = nullptr;
        mPlacement = nullptr;
        return;
    }

    if (!mPlacement)
        return;
    if (mPlacement->mNearFlag == 0xFF)
        return;

    if (mPlacement->_14 == mPlacementId) {
        if (!mPlacement->sub_7100650144(&mPlacement->mGroups[mGroupIdx], false))
            return;
    }

    actor->deleteLater(ksys::act::BaseProc::DeleteReason::_0);
}

}  // namespace uking
