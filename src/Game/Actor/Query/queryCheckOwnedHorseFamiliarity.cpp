#include "Game/Actor/Query/queryCheckOwnedHorseFamiliarity.h"
#include <evfl/Query.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::query {

CheckOwnedHorseFamiliarity::CheckOwnedHorseFamiliarity(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckOwnedHorseFamiliarity::~CheckOwnedHorseFamiliarity() = default;

int CheckOwnedHorseFamiliarity::doQuery() {
    auto* mgr = act::HorseMgr::instance();
    if (!mgr)
        return 0;

    const auto& link = mgr->getOwnedHorseLink();
    if (!link.hasProc())
        return 0;

    if (auto* horse = sead::DynamicCast<act::HorseBase>(link.getProc(nullptr, nullptr))) {
        const f32 familiarity = horse->getFamiliarity();
        if (familiarity >= 0.0f && familiarity < 0.3f)
            return 0;
        if (familiarity >= 0.3f && familiarity < 0.6f)
            return 1;
        if (familiarity >= 0.6f && familiarity < 1.0f)
            return 2;
        if (familiarity == 1.0f)
            return 3;
    }
    return 0;
}

void CheckOwnedHorseFamiliarity::loadParams(const evfl::QueryArg& arg) {}

void CheckOwnedHorseFamiliarity::loadParams() {}

}  // namespace uking::query
