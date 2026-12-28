#include "Game/Actor/Action/actionGerudoQueenWakeBoardReady.h"

#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::action {

GerudoQueenWakeBoardReady::GerudoQueenWakeBoardReady(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

GerudoQueenWakeBoardReady::~GerudoQueenWakeBoardReady() = default;

bool GerudoQueenWakeBoardReady::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GerudoQueenWakeBoardReady::enter_(ksys::act::ai::InlineParamPack* params) {
    mSafetyZone = ksys::eft::searchAndEmitELink(mActor, "SafetyZone");
    playAS("WakeBoarding", false, 0, 0, -1.0f);
}

void GerudoQueenWakeBoardReady::leave_() {
    auto* event = mSafetyZone.getEvent();
    if (!event || event->getCreateId() != u32(mSafetyZone.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        mSafetyZone.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(mSafetyZone.getEvent()->getAssetCallTable()->keyNamePos));
    mSafetyZone.getEvent()->fade(-1);
}

void GerudoQueenWakeBoardReady::loadParams_() {}

void GerudoQueenWakeBoardReady::calc_() {
    const auto pos = mActor->getMtx().getTranslation();
    f32 diameter = 0.0f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (auto* param = global->getGlobalParam())
            diameter = param->mGerudoQueenSafetyAreaRadius.ref() * 2.0f;
    }

    auto* event = mSafetyZone.getEvent();
    if (event && event->getCreateId() == u32(mSafetyZone.getCreateId())) {
        auto& params = static_cast<xlink2::EventELink*>(event)->getDelayEmitParam();
        params.position = pos;
        params.scale.set(diameter, diameter, diameter);
        params.flag1.setBit(2);
    }
    setFinished();
}

}  // namespace uking::action
