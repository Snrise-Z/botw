#include "Game/Actor/AI/aiWolfLinkNormalRoot.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WolfLinkNormalRoot::MessageReceiver::~MessageReceiver() = default;

bool WolfLinkNormalRoot::MessageReceiver::receive(const ksys::Message& message) {
    if (message.getType().value != 0)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void WolfLinkNormalRoot::MessageReceiver::resetPayload() {}

WolfLinkNormalRoot::WolfLinkNormalRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: Both the complete and deleting destructors call the warp receiver's destructor
// out of line instead of inlining its source ID and actor link resets.
WolfLinkNormalRoot::~WolfLinkNormalRoot() = default;

bool WolfLinkNormalRoot::init_(sead::Heap* heap) {
    mSensorFlags.makeAllZero();
    mLookAtFlags.makeAllZero();
    mWolfLink = sead::DynamicCast<act::WolfLink>(mActor);
    if (!mWolfLink || !mWolfLink->getParam())
        return false;
    const auto* gparams = mWolfLink->getParam()->getRes().mGParamList;
    if (!gparams)
        return false;
    mWolfLinkParam = gparams->getWolfLink();
    if (!mWolfLinkParam)
        return false;
    mAwareness = mActor->getAwareness();
    return mAwareness != nullptr;
}

void WolfLinkNormalRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

bool WolfLinkNormalRoot::changeToFollow() {
    auto& player = act::PlayerInfo::getSomeProcLink();
    if (!player.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&player, &accessor))
        return false;

    ksys::act::ai::InlineParamPack params;
    params.addFloat(0.0f, "DistanceKept", -1);
    if (ksys::act::isRidingActor(&accessor))
        params.addActor(act::PlayerInfo::instance()->getHorseLink(), "TargetActor", -1);
    else
        params.addActor(player, "TargetActor", -1);
    changeChild("追従", &params);
    return true;
}

void WolfLinkNormalRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WolfLinkNormalRoot::loadParams_() {
    getStaticParam(&mShiekSensorLeadDistance_s, "ShiekSensorLeadDistance");
    getStaticParam(&mShiekSensorGoalTolerance_s, "ShiekSensorGoalTolerance");
    getStaticParam(&mShiekSensorTargetFowardOffset_s, "ShiekSensorTargetFowardOffset");
    getStaticParam(&mBattleAggressionRange_s, "BattleAggressionRange");
    getStaticParam(&mHowlAtEnemyRange_s, "HowlAtEnemyRange");
    getStaticParam(&mUtilityWantsToHunt_s, "UtilityWantsToHunt");
    getStaticParam(&mWarpToPlayerDistance_s, "WarpToPlayerDistance");
}

}  // namespace uking::ai
