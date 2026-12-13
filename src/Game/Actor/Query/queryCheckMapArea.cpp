#include "Game/Actor/Query/queryCheckMapArea.h"
#include <evfl/Query.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Ecosystem/ecoSystem.h"

namespace uking::query {

CheckMapArea::CheckMapArea(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckMapArea::~CheckMapArea() = default;

int CheckMapArea::doQuery() {
    auto* eco = ksys::eco::Ecosystem::instance();
    if (!eco)
        return 0;

    // The area name is empty until it is looked up from the ecosystem.
    const char* area_name = &sead::SafeStringBase<char>::cNullChar;
    const sead::Vector3f& pos = mActor->getMtx().getTranslation();
    const s32 area_num = eco->getFieldMapArea(pos.x, pos.z);
    eco->getAreaNameByNum(area_num, &area_name);

    return mMapAreaName == area_name;
}

void CheckMapArea::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "MapAreaName");
}

void CheckMapArea::loadParams() {
    getDynamicParam(&mMapAreaName, "MapAreaName");
}

}  // namespace uking::query
