#include "Game/Actor/Query/queryIsOwnedHorseAssociated.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::query {

IsOwnedHorseAssociated::IsOwnedHorseAssociated(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsOwnedHorseAssociated::~IsOwnedHorseAssociated() = default;

// NON_MATCHING: clang lowers the three-way comparison on the animal type to a jump table, while
// the original keeps a linear chain of comparisons. The logic is identical.
int IsOwnedHorseAssociated::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    if (!mgr)
        return 3;

    if (*mIsRidden && !mgr->isActiveHorseLink(mgr->getRiddenHorseLink()))
        return 3;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mgr->getOwnedHorseLink(), &accessor))
        return 3;

    const sead::Vector3f& horse_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - horse_pos.x;
    const f32 dz = actor_pos.z - horse_pos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) >= 50.0f)
        return 3;

    const s32 animal_type = act::HorseBase::getRiddenAnimalType(accessor);
    if (animal_type == 3)
        return 1;
    if (animal_type == 4)
        return 4;
    if (animal_type == 6)
        return 2;
    return 0;
}

void IsOwnedHorseAssociated::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "IsRidden");
}

void IsOwnedHorseAssociated::loadParams() {
    getDynamicParam(&mIsRidden, "IsRidden");
}

}  // namespace uking::query
