#include "Game/Actor/Area/actSweepCollision.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

SweepCollision::SweepCollision(const CreateArg& arg) : AreaActor(arg) {}

SweepCollision::~SweepCollision() = default;

SweepCollision* SweepCollision::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) SweepCollision(arg);
}

ksys::phys::ContactLayer SweepCollision::getContactLayer() const {
    return ksys::phys::ContactLayer::EntityGround;
}

void SweepCollision::setUpContactLayers() {
    constexpr auto layer = ksys::phys::ContactLayer::EntityPlayer;

    if (mCollisionInfo)
        mCollisionInfo->enableLayer(layer);

    if (mContactPointInfo)
        mContactPointInfo->subscribeLayer(layer);
}

}  // namespace uking::act
