#include "Game/Actor/Action/actionSandwichDetectionAreaTagSimple.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

SandwichDetectionAreaTagSimple::SandwichDetectionAreaTagSimple(const InitArg& arg)
    : AreaActionBase(arg) {}

SandwichDetectionAreaTagSimple::~SandwichDetectionAreaTagSimple() = default;

bool SandwichDetectionAreaTagSimple::init_(sead::Heap* heap) {
    const ksys::phys::ContactLayer layers[] = {
        ksys::phys::ContactLayer::SensorObject,    ksys::phys::ContactLayer::SensorSmallObject,
        ksys::phys::ContactLayer::SensorEnemy,     ksys::phys::ContactLayer::SensorChemical,
        ksys::phys::ContactLayer::SensorQueryOnly,
    };

    mContactLayers.tryAllocBuffer(5, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    for (s32 i = 0; i < 5; ++i)
        mContactLayers[i].layer = layers[i];
    return true;
}

void SandwichDetectionAreaTagSimple::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void SandwichDetectionAreaTagSimple::leave_() {
    AreaActionBase::leave_();
}

void SandwichDetectionAreaTagSimple::loadParams_() {}

void SandwichDetectionAreaTagSimple::preObserve() {
    mTargetInArea = false;
}

bool SandwichDetectionAreaTagSimple::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (mTargetInArea)
        return true;

    mTargetInArea = accessor->hasProc();
    mTargetInArea &= !accessor->hasTag(ksys::act::tags::ExclusionFromSandwichDetection);
    mTargetInArea &= accessor->getName() != "GameROMPlayer";
    return mTargetInArea;
}

void SandwichDetectionAreaTagSimple::postObserve() {
    if (mActor) {
        if (mTargetInArea) {
            if (!mTargetInAreaPrev)
                mActor->emitBasicSigOn();
        } else if (mTargetInAreaPrev) {
            mActor->emitBasicSigOff();
        }
    }
    mTargetInAreaPrev = mTargetInArea;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
SandwichDetectionAreaTagSimple::getContactLayers() const {
    return &mContactLayers;
}

void SandwichDetectionAreaTagSimple::calc_() {
    AreaActionBase::calc_();
}

}  // namespace uking::action
