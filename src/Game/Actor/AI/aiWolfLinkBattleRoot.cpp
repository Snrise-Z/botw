#include "Game/Actor/AI/aiWolfLinkBattleRoot.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"

namespace uking::ai {

WolfLinkBattleRoot::WolfLinkBattleRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkBattleRoot::~WolfLinkBattleRoot() = default;

bool WolfLinkBattleRoot::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(getActor());
    if (!mWolfLink)
        return false;

    const auto* wolf_param = getActor()->getParam()->getRes().mGParamList->getWolfLink();
    const f32 length = wolf_param->mAttackCounterLength.ref();
    const f32 rand = wolf_param->mAttackCounterRand.ref();
    const f32 time = sead::GlobalRandom::instance()->getF32Range(length, length + rand);
    mWolfLink->mGlobalNoAtkTimer.reset(static_cast<s32>(time));
    return true;
}

void WolfLinkBattleRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // Keep the current target if it is still alive and close enough, otherwise look for a new one.
    s32 life = 0;
    {
        auto& link = mWolfLink->getTargetInfo().mTargetLink;
        ksys::act::ActorLinkConstDataAccess accessor;
        if (link.hasProc() && ksys::act::acquireActor(&link, &accessor)) {
            life = accessor.actorGetLife();
        }
    }

    bool has_target = false;
    if (life >= 1) {
        const sead::Vector3f pos = getActor()->getMtx().getTranslation();
        const sead::Vector3f* target_pos = getEnemyTargetPos(getActor());
        const f32 dx = pos.x - target_pos->x;
        const f32 dz = pos.z - target_pos->z;
        has_target = dx * dx + dz * dz < *mKeepTargetRange_d * *mKeepTargetRange_d;
    }

    if (!has_target && !mWolfLink->searchWolfLinkTarget(*mKeepTargetRange_d, 0x539, 1, 3)) {
        setFailed();
        return;
    }

    mIsBattleWallHitTimerRunning = false;
    mIsLostTargetTimerRunning = false;
    mWolfLink->mGlobalNoAtkTimer.rate = -1.0f;
    mWolfLink->resetTimer(6);

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("ダメージ後", &pack);
    } else {
        const auto* wolf_param = getActor()->getParam()->getRes().mGParamList->getWolfLink();
        const f32 length = wolf_param->mAttackCounterLength.ref();
        const f32 rand = wolf_param->mAttackCounterRand.ref();
        const f32 time = sead::GlobalRandom::instance()->getF32Range(length, length + rand);
        mWolfLink->mGlobalNoAtkTimer.reset(static_cast<s32>(time));

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("戦闘準備", &pack);
    }
}

// NON_MATCHING: codegen only. Register allocation differs around the inlined InlineParamPack
// construction and destruction loops: the loop counters and the pack base pointer are assigned
// different registers, which also changes which register pairs can be stored together; the
// branches and the child transitions are identical.
bool WolfLinkBattleRoot::changeToBattleReadyChild() {
    auto* child = getCurrentChild();
    if (!child)
        return false;

    if (!child->isFinished() && !child->isFailed())
        return true;

    if (isCurrentChild("ダメージ後")) {
        // The damage reaction ended; notify the root AI and go back to the battle ready child.
        setRootAiFlag(static_cast<ksys::act::ai::RootAiFlag>(0));
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("戦闘準備", &pack);
        return false;
    }

    if (isCurrentChild("戦闘準備")) {
        if (child->isFailed()) {
            if (!mWolfLink->searchWolfLinkTarget(*mKeepTargetRange_d, 0x539, 1, 3)) {
                setFailed();
                return false;
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("戦闘準備", &pack);
        }
    }

    // The original queries whether the current child is the chain attack child, but ignores the
    // result: the battle ready child is entered in either case.
    [[maybe_unused]] const bool is_chain_attack = isCurrentChild("戦闘連鎖攻撃");

    const auto* wolf_param = getActor()->getParam()->getRes().mGParamList->getWolfLink();
    const f32 length = wolf_param->mAttackCounterLength.ref();
    const f32 rand = wolf_param->mAttackCounterRand.ref();
    const f32 time = sead::GlobalRandom::instance()->getF32Range(length, length + rand);
    mWolfLink->mGlobalNoAtkTimer.reset(static_cast<s32>(time));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("戦闘準備", &pack);
    return false;
}

// NON_MATCHING: codegen only. The addresses of mChanceToBarkOnAttackFail_s and mBarkChance are
// computed once into callee-saved registers instead of being addressed off the object pointer,
// which also shifts which registers the child-switch blocks use and where the split blocks are
// laid out; the branches, the child transitions and the stored values are identical.
void WolfLinkBattleRoot::calc_() {
    if (!updateWolfLinkBattleTarget(this)) {
        setFinished();
        return;
    }

    if (!changeToBattleReadyChild())
        return;

    if (!isCurrentChild("戦闘準備"))
        return;

    mWolfLink->searchWolfLinkTarget(*mKeepTargetRange_d, 0x539, 1, 3);

    if (mWolfLink->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon()) {
        if (isTargetEngageable()) {
            if (canWolfLinkChainAttack(this)) {
                changeChild("戦闘連鎖攻撃");
            } else {
                ksys::act::ai::InlineParamPack pack;
                changeChild("戦闘攻撃対地");
            }
        } else {
            // The target cannot be attacked; the chance to bark accumulates while it is
            // restricted.
            if (mWolfLink->isCurrentTargetRestricted())
                mBarkChance = mBarkChance + *mChanceToBarkOnAttackFail_s;

            if (sead::GlobalRandom::instance()->getF32Range(0.0f, 1.0f) <=
                *mChanceToBarkOnAttackFail_s + mBarkChance) {
                mBarkChance = 0.0f;
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mWolfLink->getTargetInfo().mPosition, "TargetPos", -1);
                changeChild("戦闘攻撃できない", &pack);
            } else {
                const auto* wolf_param =
                    getActor()->getParam()->getRes().mGParamList->getWolfLink();
                const f32 length = wolf_param->mAttackCounterLength.ref();
                const f32 rand = wolf_param->mAttackCounterRand.ref();
                const f32 time = sead::GlobalRandom::instance()->getF32Range(length, length + rand);
                mWolfLink->mGlobalNoAtkTimer.reset(static_cast<s32>(time));
            }
        }
    }
}

// NON_MATCHING: codegen only. The life of the target is compared after the accessor has been
// destroyed in the original, while ours computes the comparison before the destructor call; the
// empty-source check is expressed as a comparison against one instead of a comparison against
// zero. The branches that are taken and the returned values are identical.
bool WolfLinkBattleRoot::isTargetEngageable() {
    if (mWolfLink->mStateFlags.isOnBit(2))
        return false;

    auto& link = mWolfLink->getTargetInfo().mTargetLink;
    s32 life;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!link.hasProc() || !ksys::act::acquireActor(&link, &accessor))
            return false;
        life = accessor.actorGetLife();
    }
    if (life < 1)
        return false;

    if (!isEnemyTargetReachableOnGround(this))
        return false;

    const sead::Vector3f pos = getActor()->getMtx().getTranslation();
    const sead::Vector3f* target_pos = getEnemyTargetPos(getActor());
    const f32 dx = pos.x - target_pos->x;
    const f32 dz = pos.z - target_pos->z;
    const bool in_range = dx * dx + dz * dz < mAttackIntiationRangeSq;
    if (!in_range)
        return false;

    if (!mWolfLink->mFlags.isOnBit(5))
        return false;

    // The target must be one of the sources the sight sensor is aware of.
    auto* awareness = getActor()->getAwareness();
    if (!awareness)
        return false;

    auto* sensor = awareness->getSensor(0);
    if (!sensor)
        return false;

    const s32 num_sources = sensor->getSourcePool().getNumSources();
    if (num_sources == 0)
        return false;

    for (s32 i = 0; i < num_sources; ++i) {
        ksys::act::AwarenessSource* source = nullptr;
        auto* sight = awareness->getSensor(0);
        if (sight && sight->getSourcePool().getNumSources() > i)
            source = sight->getSourcePool().getSource(i);

        auto* target_link = getEnemyTargetLink(getActor());
        if (target_link && *target_link == source->getTargetLink())
            return true;
    }
    return false;
}

// NON_MATCHING: codegen only. The compiler materialises the address of the spilled timer index
// and reloads mWolfLink after the sign-extended index reload, whereas the original reloads it
// before; the same timer fields are written with the same values.
void WolfLinkBattleRoot::leave_() {
    mWolfLink->mGlobalNoAtkTimer.rate = 0.0f;
    s32 index = 6;
#ifdef MATCHING_HACK_NX_CLANG
    asm("" : "+m"(index));  // Keep the timer index in memory, as in the original
#endif
    mWolfLink->setTimerRate(index, 0.0f);
}

void WolfLinkBattleRoot::loadParams_() {
    if (getStaticParam(&mAttackIntiationRange_s, "AttackIntiationRange"))
        mAttackIntiationRangeSq = *mAttackIntiationRange_s * *mAttackIntiationRange_s;
    getStaticParam(&mChanceToBarkOnAttackFail_s, "ChanceToBarkOnAttackFail");
    getStaticParam(&mUseChainAttack_s, "UseChainAttack");
    getDynamicParam(&mKeepTargetRange_d, "KeepTargetRange");
}

}  // namespace uking::ai
