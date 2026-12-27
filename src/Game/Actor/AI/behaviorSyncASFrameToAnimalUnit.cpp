#include "Game/Actor/AI/behaviorSyncASFrameToAnimalUnit.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SyncASFrameToAnimalUnit::SyncASFrameToAnimalUnit(const InitArg& arg) : Behavior(arg) {}

SyncASFrameToAnimalUnit::~SyncASFrameToAnimalUnit() = default;

bool SyncASFrameToAnimalUnit::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void SyncASFrameToAnimalUnit::enter() {}

void SyncASFrameToAnimalUnit::calc() {
    auto* list = mActor->getASList();
    if (!list)
        return;
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable)
        return;

    const s32 slot = rideable->getGearSlotMaybe();
    ksys::as::linkSequences(list, list, *mTargetBone, 0, *mSeqBank, slot);
}

void SyncASFrameToAnimalUnit::leave() {}

void SyncASFrameToAnimalUnit::loadParams() {
    getS32(&mSeqBank, "SeqBank");
    getS32(&mTargetBone, "TargetBone");
}

}  // namespace uking::behavior
