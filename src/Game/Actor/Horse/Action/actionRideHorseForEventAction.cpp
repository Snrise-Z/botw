#include "Game/Actor/Horse/Action/actionRideHorseForEventAction.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Actor/actHorseRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

RideHorseForEventAction::RideHorseForEventAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RideHorseForEventAction::~RideHorseForEventAction() = default;

bool RideHorseForEventAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RideHorseForEventAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* controller = mActor->getCharacterController())
        controller->setMotionType(ksys::act::MotionType::Hover);
}

void RideHorseForEventAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void RideHorseForEventAction::loadParams_() {}

// NON_MATCHING: the message type temporary is spilled to a different stack slot; the rest is
// identical.
void RideHorseForEventAction::calc_() {
    if (auto* horse_mgr = act::HorseMgr::instance()) {
        auto& horse_link = horse_mgr->getActiveHorseLink();
        if (horse_link.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&horse_link, &accessor)) {
                accessor.notifyParentActorMaybe(mActor);

                if (auto* ride_info = mActor->getRideInfo()) {
                    if ((ride_info->mRideState & 1) == 0)
                        ride_info->rideActorByLink(&horse_link);
                }

                sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x03800016),
                                 nullptr);
            }
        }
    }

    setFinished();
}

}  // namespace uking::action
