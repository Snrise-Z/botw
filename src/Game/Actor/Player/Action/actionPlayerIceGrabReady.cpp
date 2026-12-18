#include "Game/Actor/Player/Action/actionPlayerIceGrabReady.h"

#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
/// The ice block the player grabs once the action has finished waiting for it.
constexpr const char* cIceBlockActorName = "IceBlock";
/// Message 0x03000011, sent to the grabbed actor right after the player attached it.
constexpr u32 cGrabbedMessageType = 0x03000011;
}  // namespace

PlayerIceGrabReady::PlayerIceGrabReady(const InitArg& arg) : PlayerAction(arg) {}

PlayerIceGrabReady::~PlayerIceGrabReady() = default;

bool PlayerIceGrabReady::isChangeable() const {
    return false;
}

void PlayerIceGrabReady::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x20;
    static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);
    static_cast<uking::act::Player*>(mActor)->releaseCarriedObject(false);

    // Drop the actor the player was carrying, if any; calc_ then waits one frame before grabbing.
    if (static_cast<uking::act::Player*>(mActor)->getConnectedCalcChild()) {
        static_cast<uking::act::Player*>(mActor)->resetConnectedCalcChild(false);
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    } else {
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
    }

    if (mProcHandle.isAllocatedOrFailed())
        mProcHandle.deleteProc();

    ksys::act::InstParamPack inst_params;

    // Spawn the ice block at the player's position, keeping the player's orientation.
    sead::Vector3f pos = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
    pos.y += 2.0f;

    sead::Matrix34f mtx = static_cast<uking::act::Player*>(mActor)->mBasis;
    mtx.setTranslation(pos);

    inst_params->addMatrix(mtx);
    ksys::act::ActorCreator::instance()->requestCreateActor(
        cIceBlockActorName, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mProcHandle,
        &inst_params, nullptr, 1);
}

void PlayerIceGrabReady::leave_() {}

// NON_MATCHING: the code is identical except that the temporary holding the message type is
// placed at a different offset in the frame's local area (stack slot allocation only).
void PlayerIceGrabReady::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
        return;
    }

    auto* child = static_cast<ksys::act::Actor*>(
        static_cast<uking::act::Player*>(mActor)->getConnectedCalcChild());
    if (child) {
        if (!static_cast<uking::act::Player*>(mActor)->mIsCarryingActor) {
            static_cast<uking::act::Player*>(mActor)->mIsCarryingActor = true;

            // The ice block becomes the actor the player carries.
            static_cast<uking::act::Player*>(mActor)->mCarriedActorMass = child->getMass();
            if (auto* body = child->getMainBody())
                static_cast<uking::act::Player*>(mActor)->mCarriedActorVolume = body->getVolume();

            static_cast<uking::act::Player*>(mActor)->getASList()->setObjectValue(
                0x19, 0, static_cast<uking::act::Player*>(mActor)->mCarriedActorMass);
            static_cast<uking::act::Player*>(mActor)->getASList()->goLimpFromHeadShotMaybe(
                0x31, child->getParam()->getRes().mGParamList->getLiftable()->mLiftType.ref(), 0);
            static_cast<uking::act::Player*>(mActor)->getASList()->setObjectValue(0x11, 0, 0.0f);

            static_cast<uking::act::Player*>(mActor)->playUpperBodyAS("GrabWait", -1.0f, false);
            mProcHandle.releaseAndWakeProc();
            uking::ai::attachGrabbedActor(mActor, child, false);
            uking::ai::setCarriedStateHeldMaybe(child);
            mActor->sendMessageMaybe(*child->getMesTransceiverId(),
                                     ksys::MessageType(cGrabbedMessageType), nullptr, true);
        }
        setFinished();
        return;
    }

    if (!mProcHandle.isProcReady())
        return;

    auto* proc = mProcHandle.getProc();
    if (sead::IsDerivedFrom<ksys::act::Actor>(proc))
        proc->setConnectedCalcParent(mActor, false);
}

}  // namespace uking::action
