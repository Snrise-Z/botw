#include "Game/Sound/BattleTensionMgr.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actRegisteredEnemyList.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Sound/sndBattleBgmGroup.h"
#include "KingSystem/Sound/sndBattleTensionState.h"
#include "KingSystem/System/Timer.h"

namespace uking {

bool gIsEnduranceDungeon;

namespace {

/// Weight applied to an enemy's rank depending on its distance category.
constexpr f32 cTensionMultipliers[2] = {1.36f, 1.0f};

}  // namespace

s32 getBattleTensionDistanceType(ksys::act::BaseProcLink* link) {
    const sead::Vector3f player_pos = act::getPlayerPosition();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    const sead::Matrix34f& mtx = accessor.getActorMtx();

    const sead::Vector3f& pos = mtx.getTranslation();
    const f32 dx = pos.x - player_pos.x;
    const f32 dz = pos.z - player_pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    const f32 dy = sead::Mathf::abs(pos.y - player_pos.y);

    if (gIsEnduranceDungeon) {
        if (dist < 13.0f && dy < 8.0f)
            return 0;
        if (dist < 56.0f && dy < 20.0f)
            return 1;
    } else {
        if (dist < 13.0f && dy < 8.0f)
            return 0;
        if (dist < 41.0f && dy < 20.0f)
            return 1;
    }

    if (dy < 9999.0f && dist < 9999.0f)
        return 2;

    return -1;
}

BattleTensionMgr::BattleTensionMgr() = default;

BattleTensionMgr::~BattleTensionMgr() = default;

void BattleTensionMgr::reset() {
    for (s32 i = 0; i < 32; ++i)
        mEntries.mBuffer[i].reset();

    mHasAssassin = false;
    mHasStrongEnemy = false;
    mTensionByDistance = {};
    mEnemyCount = {};
    mTension = 0;

    gIsEnduranceDungeon = getSoundNumberForStage() == 10;
}

// NON_MATCHING: only operand order and register allocation differ. The arithmetic and control flow
// are identical; the original associates the two tension and enemy-level sums the other way round.
void BattleTensionMgr::calc() {
    mTensionByDistance[0] = 0;
    mTensionByDistance[1] = 0;
    mTensionByDistance[2] = 0;
    mHasAssassin = false;
    mHasStrongEnemy = false;
    mHasGuardianMini = false;

    for (s32 i = 0; i < 32; ++i) {
        Entry& entry = mEntries[i];
        if (!entry.mLink.hasProc())
            continue;

        if (entry.mUnregistered) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&entry.mLink, &accessor);

            if (accessor.checkFlag2(0x1a)) {
                entry.reset();
            } else if (!accessor.checkFlag2(0x1f)) {
                ksys::Timer::update(&entry.mTimer, -1.0f);
                if (entry.mTimer <= 0.0f)
                    entry.reset();
            }
        } else {
            const s32 distance_type = getBattleTensionDistanceType(&entry.mLink);
            if (entry.mDistanceType <= distance_type) {
                entry.mTimer = 10.0f;
                entry.mDistanceType = distance_type;
            } else {
                ksys::Timer::update(&entry.mTimer, -1.0f);
                if (entry.mTimer <= 0.0f) {
                    entry.mTimer = 10.0f;
                    entry.mDistanceType = distance_type;
                }
            }
        }

        if (static_cast<u32>(entry.mDistanceType) <= 1) {
            const s32 rank = act::getEnemyRank(&entry.mLink);
            const s32 score =
                static_cast<s32>(static_cast<f32>(rank) * cTensionMultipliers[entry.mDistanceType]);
            mTensionByDistance[entry.mDistanceType] += score;

            if (ksys::act::hasTag(&entry.mLink, ksys::act::tags::TeamAssassin)) {
                mHasAssassin = true;
                mHasStrongEnemy = true;
            } else if (ksys::act::hasTag(&entry.mLink, ksys::act::tags::TeamLynel)) {
                mHasStrongEnemy = true;
            } else if (ksys::act::hasTag(&entry.mLink, ksys::act::tags::TeamGuardianMini)) {
                mHasGuardianMini = true;
            }
        }
    }

    mTension = mTensionByDistance[0] + mTensionByDistance[1];

    const s32 enemy_level = mEnemyCount[0] + mEnemyCount[1] + mEnemyCount[2];

    if (auto* group = ksys::snd::getBattleBgmGroup()) {
        ksys::snd::BattleTensionState state{};
        state.tension = mTension;
        if (mTension > 0)
            state.flag_c = mHasStrongEnemy;
        state.enemy_level = enemy_level;

        state.nearby_enemy_count = act::countRegisteredEnemiesWithFlags2Bit25NearPlayer(
            &act::DamageInfoMgr::instance()->getRegisteredEnemyList(), -1.0f);
        state.flag_b = act::DamageInfoMgr::instance()->getRegisteredEnemyList().mAnyEnemyRegistered;
        state.flag_a = mIsInBattle;
        state.flag_d = mHasGuardianMini;

        group->setBattleTensionState(state);
    }

    mEnemyCount[0] = 0;
    mEnemyCount[1] = 0;
    mEnemyCount[2] = 0;
    mIsInBattle = false;
}

void BattleTensionMgr::addActor(ksys::act::BaseProc* proc) {
    mLock.lock();

    s32 index = -1;
    bool already_registered = false;
    for (u32 i = 0; i < 32; ++i) {
        Entry& entry = mEntries[i];
        if (entry.mLink.hasProcById(proc)) {
            entry.mUnregistered = false;
            already_registered = true;
            break;
        }
        if (index < 0 && !entry.mLink.hasProc())
            index = i;
    }

    if (!already_registered && index >= 0) {
        Entry& entry = mEntries[index];
        entry.reset();
        entry.mLink.acquire(proc, false);
    }

    mLock.unlock();
}

void BattleTensionMgr::releaseActor(ksys::act::BaseProc* proc) {
    mLock.lock();

    for (u32 i = 0; i < 32; ++i) {
        Entry& entry = mEntries[i];
        if (entry.mLink.hasProcById(proc)) {
            entry.mUnregistered = true;
            entry.mTimer = 10.0f;
            break;
        }
    }

    mLock.unlock();
}

}  // namespace uking
