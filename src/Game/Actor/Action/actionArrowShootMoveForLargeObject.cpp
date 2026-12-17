#include "Game/Actor/Action/actionArrowShootMoveForLargeObject.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

ArrowShootMoveForLargeObject::ArrowShootMoveForLargeObject(const InitArg& arg)
    : ArrowShootMove(arg) {}

ArrowShootMoveForLargeObject::~ArrowShootMoveForLargeObject() = default;

void ArrowShootMoveForLargeObject::enter_(ksys::act::ai::InlineParamPack* params) {
    ArrowShootMove::enter_(params);
    mIsStickSEPlayed = false;
}

void ArrowShootMoveForLargeObject::loadParams_() {
    ArrowShootMove::loadParams_();
    getStaticParam(&mRayCastDist_s, "RayCastDist");
    getStaticParam(&mCallSEKeyAtStick_s, "CallSEKeyAtStick");
    getDynamicParam(&mIsReInitShoot_d, "IsReInitShoot");
}

void ArrowShootMoveForLargeObject::calc_() {
    if (*mIsReInitShoot_d)
        initShoot();

    ArrowShootMove::calc_();
}

f32 ArrowShootMoveForLargeObject::getStickOffset() {
    return *mRayCastDist_s * 0.5f;
}

f32 ArrowShootMoveForLargeObject::getRayCastExtraDist() {
    return *mRayCastDist_s;
}

bool ArrowShootMoveForLargeObject::isSpecialHitActor(
    ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    if (accessor->hasTag(ksys::act::tags::IsIceMakerBlock))
        return true;

    return accessor->getName() == "GanonTornado";
}

// NON_MATCHING: the temporary MessageType is stored in the same stack slot as the discarded
// effect handle; the original keeps the two temporaries in separate stack slots.
void ArrowShootMoveForLargeObject::onHitSpecialActor(
    bool* is_hit, ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasTag(ksys::act::tags::IsIceMakerBlock)) {
        *is_hit = false;
        return;
    }

    getActor()->sendMessageMaybe(*accessor->getMessageTransceiverId(),
                                 ksys::MessageType(0x08000004), nullptr, true);
    ksys::eft::searchAndEmitELink(getActor(), "Fade");
    onStick();
    getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

void ArrowShootMoveForLargeObject::onStick() {
    if (mIsStickSEPlayed)
        return;

    if (mCallSEKeyAtStick_s.isEmpty())
        return;

    ksys::snd::searchAndEmitSLink(getActor(), mCallSEKeyAtStick_s.cstr(), false);
    mIsStickSEPlayed = true;
}

}  // namespace uking::action
