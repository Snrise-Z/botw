#include "Game/Actor/AI/aiMagicBattle.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

MagicBattle::MagicBattle(const InitArg& arg) : EnemyBattle(arg) {}

MagicBattle::~MagicBattle() = default;

bool MagicBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void MagicBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    ksys::act::InstParamPack pack;
    sead::FixedSafeString<32> name;
    pack->addPosition(actor->getMtx().getTranslation());
    setupMagicCreateParams(name, pack);

    ksys::act::ActorCreator::instance()->requestCreateActor(
        name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle, &pack,
        nullptr, 1);

    mIsMagicAttack = false;
    EnemyBattle::enter_(params);
}

void MagicBattle::calc_() {
    mIsMagicAttack = static_cast<s32>(sead::GlobalRandom::instance()->getU32(100)) < *mMagicPer_s;

    if (mHandle.hasProcCreationFailed())
        mHandle.deleteProcIfFailed();

    if (!mHandle.isAllocatedOrFailed()) {
        auto* actor = getActor();
        ksys::act::InstParamPack pack;
        sead::FixedSafeString<32> name;
        pack->addPosition(actor->getMtx().getTranslation());
        setupMagicCreateParams(name, pack);

        ksys::act::ActorCreator::instance()->requestCreateActor(
            name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle, &pack,
            nullptr, 1);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("魔法攻撃")) {
            resetAttackIntervalTimer();
            changeToBattlePrepare();
            return;
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("戦闘準備")) {
            if (canChangeToMagicAttack()) {
                changeToMagicAttackChild();
                return;
            }
        }
    }

    if (isCurrentChild("魔法攻撃")) {
        child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");
    } else {
        EnemyBattle::calc_();
    }
}

void MagicBattle::changeToMagicAttackChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(&mHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("魔法攻撃", &pack);
}

void MagicBattle::leave_() {
    EnemyBattle::leave_();
    mHandle.deleteProc();
}

void MagicBattle::setupMagicCreateParams(sead::FixedSafeString<32>& name,
                                         ksys::act::InstParamPack& pack) {
    auto* actor = getActor();
    name.copy(mMagicName_s);

    const f32 attack_power =
        *mAttackPowDirect_s < 0 ?
            static_cast<f32>(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref()) *
                *mAttackRatio_s :
            static_cast<f32>(*mAttackPowDirect_s);

    pack->add(static_cast<s32>(attack_power), "AttackPower");
    pack->add(static_cast<f32>(*mEnlargeTime_s), "ScaleTime");
    pack->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(pack, *mBreathSize_s);
}

bool MagicBattle::canChangeToMagicAttack() {
    if (mIsMagicAttack) {
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy != nullptr) {
            if (enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon())
                return EnemyBattle::tryStartGlobalNoAtkTime();
        }
    }

    return false;
}

void MagicBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mMagicName_s, "MagicName");
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mAttackPowDirect_s, "AttackPowDirect");
}

}  // namespace uking::ai
