#include "Game/Actor/Player/Action/actionPlayerHellNoFade.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

PlayerHellNoFade::PlayerHellNoFade(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: the compiler pairs adjacent identity-matrix stores differently and schedules the
// translation loads earlier, so the function is 20 bytes shorter; the stored values are identical.
void PlayerHellNoFade::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x100;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x200;

    const xlink2::HandleSLink handle = ksys::snd::searchAndEmitSLink(mActor, "warp", false);
    (void)handle;

    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(*mCleaningTime_s);
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
    static_cast<uking::act::Player*>(mActor)->respawnAtRestartPos();

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                0.0f);
    player->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                0.0f);

    if (auto* controller = mActor->getCharacterController()) {
        controller->setGravityFactor(0.0f);
        controller->setVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
        controller->setRigidBodyState(true, -1);
        controller->setMotionType(ksys::act::MotionType::Hover);
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName("Player")) {
        if (auto* cleaning_body = body_set->findBodyByHavokName("Cleaning")) {
            cleaning_body->addToWorld();

            const sead::Vector3f& pos = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
            sead::Matrix34f transform(1.0f, 0.0f, 0.0f, pos.x, 0.0f, 1.0f, 0.0f, pos.y, 0.0f, 0.0f,
                                      1.0f, pos.z);
            cleaning_body->setTransform(transform);
        }
    }

    if (auto* placement_mgr = ksys::map::PlacementMgr::instance())
        placement_mgr->mReadyFrameCount = 0;
}

void PlayerHellNoFade::leave_() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    player->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                1.0f);
    player->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                1.0f);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x80000;

    if (auto* controller = mActor->getCharacterController()) {
        controller->setGravityFactor(1.0f);
        controller->setRigidBodyState(false, -1);
        controller->setMotionType(ksys::act::MotionType::Normal);
    }
}

void PlayerHellNoFade::loadParams_() {
    getStaticParam(&mCleaningTime_s, "CleaningTime");
}

void PlayerHellNoFade::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateLock.lock();
        player->mStateFlags2 |= 0x8;
        player->mStateLock.unlock();
    }

    if (!(static_cast<uking::act::Player*>(mActor)->mActionTimer.value <= sead::Mathf::epsilon())) {
        static_cast<uking::act::Player*>(mActor)->mActionTimer.update();
        return;
    }

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName("Player")) {
        if (auto* cleaning_body = body_set->findBodyByHavokName("Cleaning"))
            cleaning_body->removeFromWorld();
    }

    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (!placement_mgr || placement_mgr->mReadyFrameCount > 10)
        setFinished();
}

bool PlayerHellNoFade::isChangeable() const {
    return false;
}

}  // namespace uking::action
