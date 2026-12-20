#include "Game/Actor/actMapConst.h"

namespace uking::act {

MapConstPassive::~MapConstPassive() = default;

MapConstPassive* MapConstPassive::construct(const ksys::act::BaseProc::CreateArg& arg,
                                            sead::Heap* heap) {
    return new (heap, std::nothrow) MapConstPassive(arg);
}

void MapConstPassive::enterCalcSetup() {
    MapConstPassiveBase::enterCalcSetup();
}

void MapConstPassive::onEnterCalcInit() {
    MapConstPassiveBase::onEnterCalcInit();
}

}  // namespace uking::act
