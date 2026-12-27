#include "Game/Actor/AI/aiWindBoxPlace.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

WindBoxPlace::WindBoxPlace(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WindBoxPlace::~WindBoxPlace() = default;

bool WindBoxPlace::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WindBoxPlace::enter_(ksys::act::ai::InlineParamPack*) {
    mWindBox.activate();
    mActor->refreshState();
}

void WindBoxPlace::calc_() {
    mActor->refreshState();
    if (ksys::world::Manager::instance()->getStageType() == ksys::StageType::OpenWorld)
        return;

    sead::Matrix34f offset;
    offset.makeT(0.0f, mActor->getScale().y, 0.0f);
    sead::Matrix34f transform;
    mActor->getHomeMtx(&transform);
    transform.setMul(transform, offset);
    mWindBox.setTransform(transform);
}

void WindBoxPlace::leave_() {
    mWindBox.deactivate(true);
}

bool WindBoxPlace::hasUpdateForPreDeleteCb() {
    return true;
}

bool WindBoxPlace::updateForPreDelete() {
    return mWindBox.updateForPreDelete();
}

void WindBoxPlace::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getMapUnitParam(&mDirection_m, "Direction");
    getMapUnitParam(&mWindSpeed_m, "WindSpeed");
}

}  // namespace uking::ai
