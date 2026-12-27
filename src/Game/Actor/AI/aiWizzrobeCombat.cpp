#include "Game/Actor/AI/aiWizzrobeCombat.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWizzrobe.h"

namespace uking::ai {

WizzrobeCombat::WizzrobeCombat(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WizzrobeCombat::~WizzrobeCombat() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        if (mSummonBufferSize_s) {
            sead::FixedSafeString<64> name;
            for (s32 i = 0; i < *mSummonBufferSize_s; ++i) {
                name.format("%s_%d", mSummonBufferKey_s.cstr(), i);
                ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
            }
        }
    }
}

bool WizzrobeCombat::init_(sead::Heap* heap) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    sead::FixedSafeString<64> name;
    for (s32 i = 0; i < *mSummonBufferSize_s; ++i) {
        name.format("%s_%d", mSummonBufferKey_s.cstr(), i);
        if (!ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap))
            return false;
    }

    mMagicWeatherType = 0;
    mCurrentSummonInfo = nullptr;
    loadSummonActorInfo();
    return true;
}

// NON_MATCHING: the compiler emits the operands of the two equality comparisons that detect the end
// of the token iterator in the opposite order; the compared values and the result are the same.
void WizzrobeCombat::loadSummonActorInfo() {
    for (auto& info : mSummonActorInfos) {
        info.mName.clear();
        info.mHasTag = false;
    }

    if (const auto* wizzrobe = getGParamList()->getWizzrobe()) {
        mMagicWeatherType = wizzrobe->mMagicWeatherType.ref();

        s32 idx = 0;
        const sead::SafeString summon_names = wizzrobe->mSummonActorName.ref();
        for (auto it = summon_names.tokenBegin(","); it != summon_names.tokenEnd(","); ++it) {
            it.get(&mSummonActorInfos[idx].mName);
            if (!mSummonActorInfos[idx].mName.isEmpty())
                ++idx;
            if (idx == 2)
                break;
        }
    }

    if (auto* info_data = ksys::act::InfoData::instance()) {
        for (auto& info : mSummonActorInfos) {
            if (info.mName.isEmpty())
                continue;
            info_data->getInvalidLifeConditions(info.mName.cstr(), info.mInvalidLifeConditions);
            info.mHasTag = info_data->hasTag(info.mName.cstr(), 0xd3231bed);
        }
    }
}

// NON_MATCHING: the entry count is if-converted into conditional selects instead of a
// conditional-set plus a conditional-increment, and the modulo by that count is strength-reduced to
// a bitwise AND, so the frame is also smaller by one saved register. Every branch, load and call is
// in the same order and the computed index is identical.
void WizzrobeCombat::enter_(ksys::act::ai::InlineParamPack* params) {
    mWeatherMagicRequested = false;

    if (*mSummonCount_a < *mSummonCount_s) {
        if (mSummonHandle.isAllocatedOrFailed()) {
            if (!mSummonHandle.isProcReady() && mSummonHandle.hasProcCreationFailed()) {
                mSummonHandle.deleteProcIfFailed();
                mSummonHandle.deleteProc();
                mCurrentSummonInfo = nullptr;
                mSummonRetryCount = 0;
                requestCreateSummonActor();
            }
        } else {
            mSummonHandle.deleteProc();
            mCurrentSummonInfo = nullptr;
            mSummonRetryCount = 0;
            requestCreateSummonActor();
        }
    }

    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        mForceAttack = true;
        if (sead::GlobalRandom::instance()->getS32Range(1, 100) <= 20 &&
            checkNearTargetWithRandomRoll()) {
            changeToWeaponAttack();
            return;
        }
    }

    changeToMove();
}

KSYS_ALWAYS_INLINE inline void WizzrobeCombat::requestCreateSummonActor() {
    s32 num_entries = 0;
    for (const auto& info : mSummonActorInfos)
        num_entries += !info.mName.isEmpty();

    if (mSummonActorInfos[0].mName.isEmpty())
        return;
    if (num_entries < 1)
        return;

    s32 idx = (sead::GlobalRandom::instance()->getU32() & 0x7fffffff) % num_entries;
    s32 chosen = -1;
    for (s32 i = 0; i < mSummonActorInfos.size(); ++i) {
        if (mSummonActorInfos[i].mName.isEmpty())
            continue;
        if (idx == 0) {
            chosen = i;
            break;
        }
        --idx;
    }
    if (chosen < 0)
        return;

    mCurrentSummonInfo = &mSummonActorInfos[chosen];
    ksys::act::ActorCreator::instance()->requestCreateActor(
        mSummonActorInfos[chosen].mName.cstr(),
        ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mSummonHandle, nullptr, nullptr,
        1);
}

bool WizzrobeCombat::hasMissingNumberedPartActor() const {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    sead::FixedSafeString<64> name;
    for (s32 i = 0; i < *mSummonBufferSize_s; ++i) {
        name.format("%s_%d", mSummonBufferKey_s.cstr(), i);
        if (!ksys::act::getActorPartsActor(enemy->getPartsActorList(), name).hasProc())
            return true;
    }
    return false;
}

// NON_MATCHING: the compiler materializes the first name's contribution to the count as a boolean
// and shares the filter cleanup between the found and exhausted paths.
bool WizzrobeCombat::isSummonActorNearby() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    s32 count = 0;
    for (const auto& info : mSummonActorInfos) {
        if (info.mName.isEmpty())
            break;
        ++count;
    }

    const auto pos = mActor->getMtx().getTranslation();
    IsEnemyOrAwarenessSearchTargetFilter filter;
    while (auto* source = awareness->getSourcePool().getNextSource(&filter)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor) ||
            !accessor.isStateCalc())
            continue;

        const auto diff = pos - accessor.getActorMtx().getTranslation();
        if (diff.x * diff.x + diff.z * diff.z < 50.0f * 50.0f) {
            for (s32 i = 0; i < count; ++i) {
                if (mSummonActorInfos[i].mName == accessor.getName())
                    return true;
            }
        }
    }
    return false;
}

bool WizzrobeCombat::checkNearTargetWithRandomRoll() {
    sead::Vector3f diff = *getEnemyTargetPos(mActor);
    diff -= mActor->getMtx().getTranslation();
    if (!(diff.length() < uking::act::getWeaponAttackRange(mActor, 0) * 1.5f))
        return false;

    auto* link = getEnemyTargetLink(mActor);
    if (!link || ksys::act::isPlayerProfile(link))
        return true;

    if (mForceAttack)
        return true;

    return sead::GlobalRandom::instance()->getS32Range(1, 100) < 16;
}

void WizzrobeCombat::changeToWeaponAttack() {
    mForceAttack = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("武器攻撃", &pack);
}

// NON_MATCHING: pure register allocation difference in the height offset computation; the
// instructions and their order are otherwise identical.
void WizzrobeCombat::changeToMove() {
    ksys::act::ai::InlineParamPack pack;

    const s32 height_level = selectMoveHeightLevel();
    mMoveHeightLevel = height_level;

    sead::Vector3f dir = *mTargetOffset_s;
    dir.y = 0.0f;
    dir.rotate(*uking::ai::getEnemyTargetMtx(mActor));
    dir.y = mTargetOffset_s->y + static_cast<f32>(mMoveHeightLevel) * *mHeightOffset_s;

    pack.addVec3(*getEnemyTargetPos(mActor) + dir, "TargetPos", -1);
    pack.addVec3(*getEnemyTargetPos(mActor), "AttPos", -1);
    changeChild("移動", &pack);
}

void WizzrobeCombat::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WizzrobeCombat::loadParams_() {
    getStaticParam(&mWeatherMagicRate_s, "WeatherMagicRate");
    getStaticParam(&mSummonRate_s, "SummonRate");
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mMaxHeightLevel_s, "MaxHeightLevel");
    getStaticParam(&mSummonCount_s, "SummonCount");
    getStaticParam(&mAttackLength_s, "AttackLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

}  // namespace uking::ai
