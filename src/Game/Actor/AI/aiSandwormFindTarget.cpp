#include "Game/Actor/AI/aiSandwormFindTarget.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

namespace {

bool canReachTarget(ksys::act::Actor* actor) {
    const auto target = *getEnemyTargetPos(actor);
    auto* nav = actor->getNavMeshCharacter();
    const f32 tolerance = nav ? nav->getSearchRadius() * nav->getSearchRadiusScale() : 0.0f;
    return uking::act::checkNavMeshLineOfSightFromActorToTargetWithRadius(actor, &target, nullptr,
                                                                          tolerance, 3.0f);
}

}  // namespace

SandwormFindTarget::SandwormFindTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormFindTarget::~SandwormFindTarget() = default;

bool SandwormFindTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline bool SandwormFindTarget::isBeyondAttackRange(ksys::act::Actor* actor) const {
    const auto pos = actor->getMtx().getTranslation();
    const auto delta = *getEnemyTargetPos(actor) - pos;
    return delta.x * delta.x + delta.z * delta.z > sead::Mathf::square(*mAttackRange_s);
}

inline bool SandwormFindTarget::isTargetLost(ksys::act::Actor* actor) const {
    const auto target = *getEnemyTargetPos(actor);
    const auto delta = target - actor->getMtx().getTranslation();
    if (delta.y < *mLostVMin_s || *mLostVMax_s < delta.y)
        return true;
    const f32 distance = sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z);
    return distance > *mLostRange_s || isPosInNonAutoPlacementArea(target);
}

void SandwormFindTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mLostTimerMin = mLostTimerMax = *mLostTimer_s;
    if (isBeyondAttackRange(mActor) || !canReachTarget(mActor))
        changeToMove();
    else if (isTargetLost(mActor))
        changeToThreaten();
    else
        changeToBattle();
    uking::act::restoreTgtBodyContactLayer(mActor);
}

void SandwormFindTarget::changeToMove() {
    auto* actor = mActor;
    const auto target = *getEnemyTargetPos(actor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    if (auto* sensor = uking::act::getActorAttackSensor(actor)) {
        const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
        sensor->setAttackParams(0.0f, 0x2000, 0xc, attack->mPower.ref(),
                                attack->mImpulseLarge.ref(), 0, attack->mGuardBreakPower.ref(), -1,
                                false, 1, -1);
    }
    changeChild("移動", &pack);
}

void SandwormFindTarget::changeToThreaten() {
    const auto target = *getEnemyTargetPos(mActor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("威嚇", &pack);
}

void SandwormFindTarget::changeToBattle() {
    const auto target = *getEnemyTargetPos(mActor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("戦闘", &pack);
}

void SandwormFindTarget::leave_() {
    uking::act::setTgtBodyContactLayerSensorQueryOnly(mActor);
}

void SandwormFindTarget::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
}

}  // namespace uking::ai
