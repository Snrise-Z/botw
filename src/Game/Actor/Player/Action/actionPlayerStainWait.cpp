#include "Game/Actor/Player/Action/actionPlayerStainWait.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

PlayerStainWait::PlayerStainWait(const InitArg& arg)
    : PlayerAction(arg), mColorChangeMaterialIndex(-1),
      mMessageTransceiver(mActor ? static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor) :
                                   nullptr),
      mMatrix(sead::Matrix34f::ident) {}

PlayerStainWait::~PlayerStainWait() = default;

bool PlayerStainWait::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerStainWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;

    const sead::SafeString& current_as = mActor->getASList()->getCurrentASName(0, 0);
    if (current_as != "DemoWait") {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                            -1.0f);
    }

    mMatrix = mActor->getMtx();
    mColorChangeMaterialIndex = -1;
}

// NON_MATCHING: the outgoing message type temporary is placed at a different stack slot.
void PlayerStainWait::leave_() {
    mActor->setMtx(mMatrix, false, true);

    ksys::act::ActorLinkConstDataAccess accessor;
    auto* armors = static_cast<uking::act::Player*>(mActor)->getArmors();
    for (s32 i = 0; i < 3; ++i) {
        ksys::act::acquireActor(&armors->getLink(i), &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x80000ba), nullptr, true);
    }
}

// NON_MATCHING: the compiler schedules the matrix multiplication differently and orders the
// material index comparison differently; it also places the outgoing message type temporary at a
// different stack slot. The logic is identical.
void PlayerStainWait::calc_() {
    f32 angle = 0.0f;
    if (auto* controller = ksys::frm::SeadController::getInstance())
        angle = controller->getRightStick().x * 0.15f;

    sead::Matrix34f rotation;
    rotation.makeR(sead::Vector3f(0.0f, angle, 0.0f));

    sead::Matrix34f mtx;
    mtx.setMul(mActor->getMtx(), rotation);
    mActor->setMtx(mtx, false, false);

    const s32 material_index = ksys::gdt::getFlag_ColorChange_MaterialIndex(false);
    if (material_index >= 1 && material_index != mColorChangeMaterialIndex) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto* armors = static_cast<uking::act::Player*>(mActor)->getArmors();
        for (s32 i = 0; i < 3; ++i) {
            ksys::act::acquireActor(&armors->getLink(i), &accessor);
            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                            ksys::MessageType(0x80000b9), nullptr, true);
        }
        mColorChangeMaterialIndex = material_index;
    }

    setFinished();
}

bool PlayerStainWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
