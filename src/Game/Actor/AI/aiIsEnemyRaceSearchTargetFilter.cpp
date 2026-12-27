#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"

namespace uking::ai {

bool IsEnemyRaceSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    const auto* race = mActor->getParam()->getRes().mGParamList->getEnemyRace();
    if (race->mTargetActorType.ref().isEmpty())
        return false;

    auto* link = &source->getTargetLink();
    if (isLinkedNpcFlagBit2000Set(link) || ksys::act::hasTag(link, ksys::act::tags::EnemyNotTarget))
        return false;

    if (ksys::act::isPlayerProfile(link)) {
        if (mFlags & 1)
            return false;
        if ((mFlags & 4) && uking::act::isActorInEnemyTeamOfLink(mActor, link))
            return false;
    } else if (mFlags & 2) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (accessor.getProfile() != "WolfLink")
            return false;
    }

    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(link, &target);
    return uking::act::isEnemyRaceTargetByTag(mActor, target) ||
           uking::act::isInEnemyRaceTargetActorType(mActor, target.getProfile());
}

}  // namespace uking::ai
