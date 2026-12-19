#include "Game/Actor/Player/Action/actionPlayerEventStartWait.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerEventStartWait::PlayerEventStartWait(const InitArg& arg) : PlayerAction(arg) {}

PlayerEventStartWait::~PlayerEventStartWait() = default;

// NON_MATCHING: the compiler loads the actor pointer at the start of the squat branch instead of
// before the branch test; the calls and logic are otherwise identical.
void PlayerEventStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 state_flags = static_cast<uking::act::Player*>(mActor)->mStateFlags;
    const bool is_squatting = state_flags & 4;

    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 4;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x200;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x40;

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted =
        static_cast<uking::act::Player*>(mActor)->mDoCommand == 0x12;

    mIsASHoldEvent = false;

    if (auto* controller = mActor->getCharacterController())
        controller->setVelocity(sead::Vector3f::zero);

    if (is_squatting) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SquatWait", true,
                                                                            -1.0f);
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 4;
        if (auto* controller = mActor->getCharacterController())
            controller->setForm(static_cast<uking::act::Player*>(mActor)->mCrouchingFormIndex);

        static_cast<uking::act::Player*>(mActor)->getAwarenessSourceHolder()->getSource()->setFlag(
            0, true);
    } else if (state_flags & 0x400) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimWait", true,
                                                                            -1.0f);
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    } else if (static_cast<uking::act::Player*>(mActor)->isRidingMotorcycle()) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("MotorcycleWait", true,
                                                                            -1.0f);
    } else if (static_cast<uking::act::Player*>(mActor)->isRidingHorse()) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("HorseWait", true,
                                                                            -1.0f);
    } else if (static_cast<uking::act::Player*>(mActor)->isStaminaExhaustedImpl()) {
        const sead::SafeString& current_as =
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0);
        if (current_as != "StaminaOut")
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("StaminaOut", true,
                                                                                -1.0f);
    } else {
        static_cast<uking::act::Player*>(mActor)->updateWaitAS();
    }

    mWaitTimer = 0.0f;
    ksys::evt::Manager::instance()->setEventStartWaitActive(true);
}

void PlayerEventStartWait::leave_() {
    if (static_cast<uking::act::Player*>(mActor)->isSquatting()) {
        auto* event = ksys::evt::Manager::instance()->getActiveEvent();
        if (!event || !event->hasFlag(ksys::evt::Event::Flag::EnableSquatInEvent)) {
            if (auto* controller = mActor->getCharacterController())
                controller->setForm(static_cast<uking::act::Player*>(mActor)->mStandingFormIndex);

            static_cast<uking::act::Player*>(mActor)
                ->getAwarenessSourceHolder()
                ->getSource()
                ->setFlag(0, false);
        }
    }

    ksys::evt::Manager::instance()->setEventStartWaitActive(false);
}

// NON_MATCHING: the compiler converts the event-state check into a single bit test and orders the
// resulting cases differently instead of using the original's branch chain; the logic is identical.
void PlayerEventStartWait::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateLock.lock();
        player->mStateFlags2 |= 0x4000;
        player->mStateLock.unlock();
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
        const sead::SafeString& current_as =
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0);
        if (current_as != "DemoWait") {
            if (!static_cast<uking::act::Player*>(mActor)->isRidingHorse() &&
                !static_cast<uking::act::Player*>(mActor)->isSquatting())
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait",
                                                                                    true, -1.0f);
        }
    }

    {
        const sead::SafeString& current_as =
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0);
        if (current_as == "StaminaOut") {
            if (!static_cast<uking::act::Player*>(mActor)->isStaminaExhaustedImpl()) {
                if (static_cast<uking::act::Player*>(mActor)->isSquatting())
                    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(
                        "SquatWait", true, -1.0f);
                else
                    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(
                        "Wait", true, -1.0f);
            }
        }
    }

    if (mWaitTimer >= 3.0f && ksys::evt::Manager::instance()->getActiveContext() == nullptr) {
        setFailed();
        mIsASHoldEvent = true;
    }
    mWaitTimer += 1.0f;

    const bool is_child_ready = static_cast<uking::act::Player*>(mActor)->mIsChildActorReady;
    const bool event_related =
        mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered));

    if (is_child_ready) {
        if (!event_related) {
            setFailed();
            mIsASHoldEvent = true;
        }
    } else {
        if (event_related)
            static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    }
}

bool PlayerEventStartWait::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
