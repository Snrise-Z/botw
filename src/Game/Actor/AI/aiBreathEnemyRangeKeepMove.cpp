#include "Game/Actor/AI/aiBreathEnemyRangeKeepMove.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

BreathEnemyRangeKeepMove::BreathEnemyRangeKeepMove(const InitArg& arg) : EnemyRangeKeepMove(arg) {}

BreathEnemyRangeKeepMove::~BreathEnemyRangeKeepMove() = default;

bool BreathEnemyRangeKeepMove::init_(sead::Heap* heap) {
    return EnemyRangeKeepMove::init_(heap);
}

void BreathEnemyRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRangeKeepMove::enter_(params);
    mBreathInterrupted = false;
    mBreathLoopTimer.reset(0.0f);
    changeChild("ブレス開始", nullptr);
}

void BreathEnemyRangeKeepMove::leave_() {
    EnemyRangeKeepMove::leave_();
    sleepPartsActor();
}

// NON_MATCHING: the name and the actor accessor use separate stack slots here. The original
// reuses the name's slot after looking up the parts link.
void BreathEnemyRangeKeepMove::sleepPartsActor() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString name = mBreathName_s.cstr();
    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
    ksys::act::ActorLinkConstDataAccess parts;
    ksys::act::acquireActor(&link, &parts);
    parts.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

// NON_MATCHING: the original reuses the name's stack slot for the accessor, whereas the
// compiler reserves both slots here. The lookup, state test and release are unchanged.
bool BreathEnemyRangeKeepMove::isPartsActorActive() const {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    const sead::SafeString name = mBreathName_s.cstr();
    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
    ksys::act::ActorLinkConstDataAccess parts;
    ksys::act::acquireActor(&link, &parts);
    return parts.isStateCalc();
}

bool BreathEnemyRangeKeepMove::handleMessage_(const ksys::Message& message) {
    constexpr u32 cStasisOn = 0x03000003;
    if (message.getType().value == cStasisOn && isPartsActorActive()) {
        sleepPartsActor();
        mBreathInterrupted = true;
    }
    return false;
}

void BreathEnemyRangeKeepMove::loadParams_() {
    EnemyRangeKeepMove::loadParams_();
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mBreathEndDist_s, "BreathEndDist");
    getStaticParam(&mBreathMinTime_s, "BreathMinTime");
}

}  // namespace uking::ai
