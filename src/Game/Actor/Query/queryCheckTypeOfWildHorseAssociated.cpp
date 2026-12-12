#include "Game/Actor/Query/queryCheckTypeOfWildHorseAssociated.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::query {

CheckTypeOfWildHorseAssociated::CheckTypeOfWildHorseAssociated(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckTypeOfWildHorseAssociated::~CheckTypeOfWildHorseAssociated() = default;

// NON_MATCHING: the animal type is kept in a register instead of being spilled to the stack, the
// registers used for the horse manager and the distance comparison condition differ. The logic is
// identical.
int CheckTypeOfWildHorseAssociated::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    auto& link = mgr->getRiddenHorseLink();
    if (!link.hasProc() || mgr->isActiveHorseLink(link))
        return 7;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);

    const sead::Vector3f& horse_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - horse_pos.x;
    const f32 dz = actor_pos.z - horse_pos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) >= 50.0f)
        return 7;

    if (!act::HorseBase::isHorse(accessor))
        return 6;

    const s32 animal_type = act::HorseBase::getRiddenAnimalType(accessor);
    switch (animal_type) {
    case 3:
        return 2;
    case 4:
        return 1;
    case 5:
        return 4;
    case 6:
        return 3;
    case 7:
        return 0;
    case 8:
        return 0;
    case 9:
        return 5;
    default:
        return 0;
    }
}

void CheckTypeOfWildHorseAssociated::loadParams(const evfl::QueryArg& arg) {}

void CheckTypeOfWildHorseAssociated::loadParams() {}

}  // namespace uking::query
