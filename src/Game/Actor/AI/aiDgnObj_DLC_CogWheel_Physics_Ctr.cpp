#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel_Physics_Ctr.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

DgnObj_DLC_CogWheel_Physics_Ctr::DgnObj_DLC_CogWheel_Physics_Ctr(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DgnObj_DLC_CogWheel_Physics_Ctr::~DgnObj_DLC_CogWheel_Physics_Ctr() = default;

bool DgnObj_DLC_CogWheel_Physics_Ctr::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DgnObj_DLC_CogWheel_Physics_Ctr::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!isCurrentChild("atk有効")) {
        mActor->emitBasicSigOn();
        changeChild("atk有効");
    }

    uking::act::setAtIgnoreObstacle(mActor, true);
}

void DgnObj_DLC_CogWheel_Physics_Ctr::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DgnObj_DLC_CogWheel_Physics_Ctr::calc_() {
    updateAttackEnabledByGearState();
}

void DgnObj_DLC_CogWheel_Physics_Ctr::updateAttackEnabledByGearState() {
    auto* gear_mgr = GearMgr::instance();
    if (!gear_mgr || !*mStateRot_s || uking::act::isSlowTimeMaybe() ||
        (gear_mgr->getFlags(gear_mgr->getDirection() ^ 1) & 4) ||
        gear_mgr->getCogWheelState() <= 0.99f) {
        if (!isCurrentChild("無効")) {
            mActor->emitBasicSigOff();
            changeChild("無効");
        }
        return;
    }

    if (!isCurrentChild("atk有効")) {
        mActor->emitBasicSigOn();
        changeChild("atk有効");
    }
}

// NON_MATCHING: the original also emits a null check for the message reference parameter; the
// compiler drops it here because the base class declares the parameter as a reference.
bool DgnObj_DLC_CogWheel_Physics_Ctr::handleMessage_(const ksys::Message& message) {
    if (!GearMgr::instance())
        return false;

    if (message.getType().value == 0x03000003) {
        if (!isCurrentChild("無効")) {
            mActor->emitBasicSigOff();
            changeChild("無効");
        }
        return false;
    }

    if (message.getType().value == 0x03000004) {
        if (!isCurrentChild("atk有効")) {
            mActor->emitBasicSigOn();
            changeChild("atk有効");
        }
        return true;
    }

    return false;
}

void DgnObj_DLC_CogWheel_Physics_Ctr::loadParams_() {
    getStaticParam(&mStateRot_s, "StateRot");
}

}  // namespace uking::ai
