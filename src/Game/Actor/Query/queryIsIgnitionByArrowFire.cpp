#include "Game/Actor/Query/queryIsIgnitionByArrowFire.h"
#include <evfl/Query.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::query {

IsIgnitionByArrowFire::IsIgnitionByArrowFire(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsIgnitionByArrowFire::~IsIgnitionByArrowFire() = default;

int IsIgnitionByArrowFire::doQuery() {
    auto* chemical = mActor->getChemicalStuff();
    if (chemical && (chemical->mFlags & (1 << 22)))
        return 1;
    return 0;
}

void IsIgnitionByArrowFire::loadParams(const evfl::QueryArg& arg) {}

void IsIgnitionByArrowFire::loadParams() {}

}  // namespace uking::query
