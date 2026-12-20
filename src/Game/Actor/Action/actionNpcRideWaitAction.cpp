#include "Game/Actor/Action/actionNpcRideWaitAction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NpcRideWaitAction::NpcRideWaitAction(const InitArg& arg)
    : NPCWaitAction(arg), mGearSpeed_d(nullptr), mGearSpeed(0.0f) {}

// NON_MATCHING: the base destructor is defined out-of-line, so the compiler emits a tail call to
// it instead of inlining the whole destructor chain; the behaviour is identical.
NpcRideWaitAction::~NpcRideWaitAction() = default;

bool NpcRideWaitAction::init_(sead::Heap* heap) {
    return NPCWaitAction::init_(heap);
}

void NpcRideWaitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getASList()->setObjectValue(10, 0, *mGearSpeed_d);
    mGearSpeed = *mGearSpeed_d;
    NPCWaitAction::enter_(params);
}

void NpcRideWaitAction::leave_() {
    NPCWaitAction::leave_();
}

void NpcRideWaitAction::loadParams_() {
    NPCWaitAction::loadParams_();
    getDynamicParam(&mGearSpeed_d, "GearSpeed");
}

// NON_MATCHING: the compiler keeps the gear value in a register instead of spilling and reloading
// it; the calls, conditions and values are identical.
void NpcRideWaitAction::calc_() {
    NPCWaitAction::calc_();

    if (!mActor || !mActor->getRideInfo()) {
        setFailed();
        return;
    }

    if (auto* cc = mActor->getCharacterController())
        cc->setSpeedScale(1.0f);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor);
    const s32 gear = accessor.getGear();
    mGearSpeed = static_cast<f32>(gear);

    if (auto* ride_info = mActor->getRideInfo()) {
        if (!ride_info->mRiddenActorLink.isAccessingSpecifiedProcUnsafe(ride_info->mOwner)) {
            auto* rider = sead::DynamicCast<ksys::act::Actor>(
                ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner));
            // The original checks the actor type once more before using the cast result.
            if (sead::IsDerivedFrom<ksys::act::Actor>(rider)) {
                uking::act::syncASFrameToRideableGearSlot(mActor->getASList(), rider, 0, 0, -1);
                mActor->getASList()->setObjectValue(10, 0, mGearSpeed);
            }
        }
    }
}

}  // namespace uking::action
