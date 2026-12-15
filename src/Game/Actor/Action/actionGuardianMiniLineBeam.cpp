#include "Game/Actor/Action/actionGuardianMiniLineBeam.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/actBeamBase.h"
#include "Game/Actor/actLineBeam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

GuardianMiniLineBeam::GuardianMiniLineBeam(const InitArg& arg) : SimpleLineBeam(arg) {}

GuardianMiniLineBeam::~GuardianMiniLineBeam() = default;

void GuardianMiniLineBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLineBeam::enter_(params);
    mIceMakerBlockLink.reset();
    mTimer.reset(static_cast<f32>(*mIceBlockBreakTime_s));
}

void GuardianMiniLineBeam::calc_() {
    SimpleLineBeam::calc_();
    notifyBeamHitPlayer();
    sendMessageToIceMakerBlockAfterTimer();
}

// NON_MATCHING: the MessageType temporary is placed in a different stack slot; all other
// instructions are identical.
void GuardianMiniLineBeam::notifyBeamHitPlayer() {
    auto* beam = sead::DynamicCast<uking::act::BeamBase>(mActor);
    if (!beam)
        return;
    auto& source_link = beam->getSourceLink();
    if (!source_link.hasProc())
        return;
    if (!uking::act::hasAttackInfo(beam))
        return;

    auto* attack_info = uking::act::getAttackInfo(beam, 0);
    if (!attack_info)
        return;
    if (!ksys::act::isPlayerProfile(&attack_info->mProcLink))
        return;

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(attack_info->mProcLink.getProc(nullptr, nullptr));
    if (!actor)
        return;

    auto* player = sead::DynamicCast<uking::act::PlayerBase>(actor);
    if (!player || !(player->mPlayerFlags3 & 1))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source_link, &accessor);
    sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x8000043), beam);
}

// NON_MATCHING: the MessageType temporary is placed in a different stack slot; all other
// instructions are identical.
void GuardianMiniLineBeam::sendMessageToIceMakerBlockAfterTimer() {
    auto* beam = sead::DynamicCast<uking::act::LineBeam>(mActor);
    if (!beam)
        return;
    if (!beam->mHasHit)
        return;
    if (!beam->mHitActorLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&beam->mHitActorLink, &accessor);

    if (!accessor.hasTag(0xF42C303)) {
        mIceMakerBlockLink.reset();
    } else if (!mIceMakerBlockLink.hasProc() || !accessor.hasProc(mIceMakerBlockLink)) {
        accessor.linkAcquire(&mIceMakerBlockLink);
    } else {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                             nullptr);
            mIceMakerBlockLink.reset();
        }
        return;
    }

    mTimer.reset(static_cast<f32>(*mIceBlockBreakTime_s));
}

void GuardianMiniLineBeam::setBeamAttackParams() {
    auto* actor = mActor;
    if (!actor)
        return;

    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x1000, 0x302, attack->mPower.ref(), attack->mImpulse.ref(), 0, 1,
                            -1, false, 1, -1);
}

void GuardianMiniLineBeam::loadParams_() {
    SimpleLineBeam::loadParams_();
    getStaticParam(&mIceBlockBreakTime_s, "IceBlockBreakTime");
}

}  // namespace uking::action
