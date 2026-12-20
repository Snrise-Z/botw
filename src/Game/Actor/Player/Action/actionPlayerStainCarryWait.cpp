#include "Game/Actor/Player/Action/actionPlayerStainCarryWait.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
// TODO: give the message type a proper name once its sender is decompiled.
constexpr u32 cMessageType = 0x08000003;
}  // namespace

PlayerStainCarryWait::PlayerStainCarryWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStainCarryWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;

    const sead::SafeString& current_as = mActor->getASList()->getCurrentASName(0, 0);
    if (current_as != "DemoWait")
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                            -1.0f);

    mReceivedGrabPouchMessage = false;
}

// NON_MATCHING: the compiler keeps the address of mActor in an extra callee-saved register and
// reloads the actor through it; only register allocation and addressing differ.
void PlayerStainCarryWait::calc_() {
    if (auto* carry_box_mgr = uking::PlayerCarryBoxMgr::instance()) {
        if (carry_box_mgr->hasActiveCarryBox()) {
            if (mActor->getASList()->getCurrentASName(1, 1) != "GrabPouchUpper") {
                mActor->getASList()->goLimpFromHeadShotMaybe(0x31, "Pouch", 0);
                static_cast<uking::act::Player*>(mActor)->playUpperBodyAS("GrabPouchUpper", -1.0f,
                                                                          false);
            }

            if (mReceivedGrabPouchMessage) {
                static_cast<uking::act::Player*>(mActor)->playFaceAS("FaceDemo046_0GrabPouchUpper");
                mReceivedGrabPouchMessage = false;
            }
        } else {
            static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
        }
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    setFinished();
}

void PlayerStainCarryWait::leave_() {
    if (auto* pause_menu = uking::ui::PauseMenuDataMgr::instance())
        pause_menu->removeGrabbedItems();
}

bool PlayerStainCarryWait::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceivedGrabPouchMessage = true;
    return true;
}

bool PlayerStainCarryWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
