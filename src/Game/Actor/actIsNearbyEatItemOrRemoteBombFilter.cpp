#include "Game/Actor/actIsNearbyEatItemOrRemoteBombFilter.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::act {

bool IsNearbyEatItemOrRemoteBombFilter::isMatch(ksys::act::AwarenessSource* source) {
    mMatchedRemoteBomb = false;
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto& link = source->getTargetLink();
    if (ksys::act::hasTag(&link, ksys::act::tags::EatItem)) {
        ksys::act::ActorLinkConstDataAccess item;
        if (ksys::act::acquireActor(&link, &item) && item.isStateCalc() &&
            (mCenter - item.getActorMtx().getTranslation()).length() < mRange)
            return true;
    }

    if (ksys::act::hasTag(&link, ksys::act::tags::ExplosivesEnemyAI)) {
        ksys::act::ActorLinkConstDataAccess bomb;
        if (ksys::act::acquireActor(&link, &bomb) && bomb.isStateCalc() &&
            bomb.getName().findIndex("RemoteBomb") != -1 &&
            (mCenter - bomb.getActorMtx().getTranslation()).length() < mRange) {
            mMatchedRemoteBomb = true;
            return true;
        }
    }
    return false;
}

}  // namespace uking::act
