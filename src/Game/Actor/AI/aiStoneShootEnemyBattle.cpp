#include "Game/Actor/AI/aiStoneShootEnemyBattle.h"

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "math/seadVector.h"
#include "random/seadGlobalRandom.h"

namespace uking::ai {

StoneShootEnemyBattle::StoneShootEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

StoneShootEnemyBattle::~StoneShootEnemyBattle() = default;

bool StoneShootEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void StoneShootEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    getActor()->resetConnectedCalcChild(false);

    ksys::act::InstParamPack pack;
    pack->addPosition(getActor()->getMtx().getTranslation());
    ksys::act::ActorCreator::addScale(pack, sead::GlobalRandom::instance()->getF32() * 0.4f + 0.8f);

    requestCreateShootActor(&mHandle, &pack);
}

void StoneShootEnemyBattle::calc_() {
    EnemyBattle::calc_();

    if (isCurrentChild("戦闘攻撃"))
        return;

    if (mHandle.hasProcCreationFailed()) {
        mHandle.deleteProcIfFailed();
    } else if (mHandle.isAllocatedOrFailed()) {
        return;
    }

    ksys::act::InstParamPack pack;
    pack->addPosition(getActor()->getMtx().getTranslation());
    ksys::act::ActorCreator::addScale(pack, sead::GlobalRandom::instance()->getF32() * 0.4f + 0.8f);

    requestCreateShootActor(&mHandle, &pack);
}

void StoneShootEnemyBattle::leave_() {
    EnemyBattle::leave_();
    mHandle.deleteProc();
    getActor()->resetConnectedCalcChild(false);
}

void StoneShootEnemyBattle::requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                                    ksys::act::InstParamPack* pack) {
    ksys::act::ActorCreator::instance()->requestCreateActor(
        mShootItemName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), handle,
        pack, nullptr, 1);
}

bool StoneShootEnemyBattle::isReadyToAttack() {
    return mHandle.isProcReady();
}

void StoneShootEnemyBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    params->addPointer(&mHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
}

void StoneShootEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mShootItemName_s, "ShootItemName");
}

}  // namespace uking::ai
