#include "Game/Actor/AI/behaviorAnimalNeckRotate.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"

namespace uking::behavior {

AnimalNeckRotate::AnimalNeckRotate(const InitArg& arg) : Behavior(arg) {}

AnimalNeckRotate::~AnimalNeckRotate() = default;

bool AnimalNeckRotate::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void AnimalNeckRotate::leave() {
    if (auto* spine = act::getBoneControlSpine(mActor)) {
        ai::clearBoneControlLookAt(mActor);
        const f32 offset = 0.0f;
        spine->setNeckAngleOffsetLR(&offset, false);
        spine->resetSpineRotRateUD();
        spine->resetSpineRetRotRateUD();
    }
}

void AnimalNeckRotate::loadParams() {
    getF32(&mLimitAngleLR, "LimitAngleLR");
    getF32(&mRotRate, "RotRate");
    getF32(&mResetRotRate, "ResetRotRate");
    getBool(&mIsUseParentRotOffset, "IsUseParentRotOffset");
}

}  // namespace uking::behavior
