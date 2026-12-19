#include "Game/AutoPlacement/AutoPlacementMgr.h"

#include <new>
#include <thread/seadDelegateThread.h>
#include <thread/seadThreadUtil.h>

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/AutoPlacement/AutoPlacement.h"
#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include "Game/AutoPlacement/AutoPlacementUtil.h"
#include "Game/GameConfig.h"
#include "Game/RadarMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Framework/frmFramework.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(AutoPlacementMgr)

// NON_MATCHING: the held actor array is initialised with individual stores instead of a bulk
// zeroing, and the member initialisers are ordered/scheduled differently.
AutoPlacementMgr::AutoPlacementMgr() = default;

// NON_MATCHING: the helper receives the manager instead of the nearby placement array, so the
// array base offset is folded into every element address; the destroyed subobjects are the same.
void AutoPlacementMgr::destroyNearbyPlacements() {
    for (s32 i = 31; i >= 0; --i)
        mNearbyPlacements[i].placement().~AutoPlacement();
}

// NON_MATCHING: the destructor body is scheduled and register-allocated differently; the nearby
// placement array destructor is outlined into destroyNearbyPlacements as in the original.
AutoPlacementMgr::~AutoPlacementMgr() {
    stopThread();

    for (auto& array : mPtrArrays)
        array.freeBuffer();

    delete[] mValues;
    mValues = nullptr;
    mNumValues = 0;

    destroyNearbyPlacements();
}

void AutoPlacementMgr::HeldActor::onActorEvent(ksys::act::Actor* actor, s32 event) {
    if (event != 1) {
        if (event != 0)
            return;

        if (mActor != actor) {
            sead::FixedSafeString<1024> name;
            if (mActor)
                name.format("保持 %p:%s    ", mActor, mActor->getName().cstr());
            else
                name.format("保持 なし    ");
        }

        if (mPlacement && mPlacement->mNearFlag != 0xFF &&
            mPlacement->mPlacementId == mPlacementId) {
            if (actor && actor->isAlive())
                mPlacement->mGroups[mGroupIdx].mNumSpawned.fetchSub(1);
            else
                mPlacement->mGroups[mGroupIdx].mNumDead++;
        }

        mActor = nullptr;
        mPlacement = nullptr;
        return;
    }

    if (!mPlacement)
        return;
    if (mPlacement->mNearFlag == 0xFF)
        return;

    if (mPlacement->mPlacementId == mPlacementId) {
        if (!mPlacement->shouldSkipGroup(&mPlacement->mGroups[mGroupIdx], false))
            return;
    }

    actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

// NON_MATCHING: the job-queued flag is accessed as a byte and the command dispatch is laid out
// as branches instead of a jump table.
void AutoPlacementMgr::threadFn(sead::Thread* thread, s64 message) {
    auto* actor_debug = ksys::act::ActorDebug::instance();
    if (actor_debug && !actor_debug->hasFlag(ksys::act::ActorDebug::Flag::EnableAutoPlacement)) {
        if (message == 5)
            mState.fetchOr(2);
        else
            mState.fetchOr(1);
        return;
    }

    if (!(mJobsQueued & 1)) {
        if (ksys::phys::System::instance()->runJobsMaybe(mThread->getName()))
            mJobsQueued |= 1;
    }

    if (mbNeedsSpawnInfoRebuild != 0) {
        mbNeedsSpawnInfoRebuild = 0;
        mAutoPlacements[9].buildSpawnInfoList(mPlacementCellX, mPlacementCellY, true);
        mJobsQueued |= 0x10;
        mAutoPlacements[9].mState = 0;

        for (u32 i = 0; i < mNumValues; ++i)
            mValues[i] = 0x7FFF;
    }

    switch (message) {
    case 1:
        cmd1();
        break;
    case 2:
        cmd2_a();
        cmd2_b();
        if (GameConfig::instance()->mAutoPlacementEnabled != 0)
            cmd2_c();
        break;
    case 4:
        cmd3();
        break;
    case 5:
        mRoadNpcRestStationMgr.spawnNpcs();
        mState.fetchOr(2);
        return;
    }

    mState.fetchOr(1);
}

// NON_MATCHING: register allocation and instruction scheduling differ.
void AutoPlacementMgr::actorCreateCallback(ksys::act::Actor* actor) {
    if (!mCurrentPlacement)
        return;

    HeldActor* held = mHeldActor;
    if (!held) {
        if (mCurrentPlacement->mNearFlag != 0xFF) {
            actor->setFlag(ksys::act::Actor::ActorFlag::IsAutoPlacementNear);
            actor->setFlag(ksys::act::Actor::ActorFlag::IsAutoPlaced);
        }
        return;
    }

    held->mGroupIdx = mHeldActorGroupIdx;
    held->mActor = actor;
    held->mPlacement = mCurrentPlacement;
    held->mPlacementId = mCurrentPlacement->mPlacementId;
    actor->mActorEventDelegate = &held->mDelegate;
    actor->setFlag(ksys::act::Actor::ActorFlag::IsAutoPlaced);
}

// NON_MATCHING: the event==0 block is placed before the event==2 block.
s32 AutoPlacementMgr::invoked3(s32 event) {
    if (event == 2) {
        const s32 count = mRefCount.fetchSub(1);
        if (count == 0)
            mRefCount.store(0);
        return count == 1;
    } else if (event == 0) {
        mRefCount.fetchAdd(1);
        preCalc();
        return 1;
    } else {
        if (!mThread)
            return 1;
        if (mRefCount.load() < 1)
            return 1;
        return mState.load() == 3;
    }
}

// NON_MATCHING: the two zero returns are merged into one conditional select.
f32 AutoPlacementMgr::invoked4(const AutoPlacementInfo::Area* area) {
    if (area->mShape || (0x41 & ~area->mFlags))
        return 0.0f;
    return 50.0f;
}

// NON_MATCHING: the nearby placement loop is strength-reduced to a pointer walk instead of an
// index multiply.
void AutoPlacementMgr::preCalc() {
    mAutoPlacements[9].stepAllRaycasts();

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 32; ++i)
        mNearbyPlacements[i].placement().stepAllRaycasts();

    mAutoPlacements[0].stepAllRaycasts();
    mAutoPlacements[1].stepAllRaycasts();
    mAutoPlacements[2].stepAllRaycasts();
    mAutoPlacements[3].stepAllRaycasts();
    mAutoPlacements[4].stepAllRaycasts();
    mAutoPlacements[5].stepAllRaycasts();
    mAutoPlacements[6].stepAllRaycasts();
    mAutoPlacements[7].stepAllRaycasts();
    mAutoPlacements[8].stepAllRaycasts();
}

void AutoPlacementMgr::stopThread() {
    mState.load();

    if (mThread) {
        mThread->quitAndDestroySingleThread(false);
        ksys::phys::System::instance()->unregisterThread(mThread, false);
        delete mThread;
        mThread = nullptr;
    }

    ksys::act::ActorSystem::instance()->setAutoPlacementCallbacks(nullptr, nullptr, nullptr);
}

// NON_MATCHING: the nearby placement loop is strength-reduced to a pointer walk instead of an
// index multiply.
bool AutoPlacementMgr::init(sead::Heap* heap) {
    auto* thread = new (heap)
        sead::DelegateThread("AutoPlacementMgr", &mThreadDelegate, heap,
                             sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
                             sead::MessageQueue::BlockType::Blocking, 0x7FFFFFFF, 0x20000, 0x10);
    mThread = thread;

    if (!thread)
        return false;

    mPtrArrays[0].allocBuffer(0x1000, heap, 8);
    mPtrArrays[1].allocBuffer(0x5DC, heap, 8);

    if (!mPtrArrays[0].isBufferReady() || !mPtrArrays[1].isBufferReady())
        return false;

    for (s32 i = 0; i < 9; ++i) {
        if (!mAutoPlacements[i].init(heap, i, 0x40, 0x100))
            return false;
    }

    if (!mAutoPlacements[9].init(heap, 0xFF, 0x40, 0))
        return false;

    for (s32 i = 0; i < 32; ++i) {
        mNearbyPlacements[i].mActor = nullptr;
        mNearbyPlacements[i].mbActive = 0;
        mNearbyPlacements[i].mbSpawnInfoSet = 0;
        if (!mNearbyPlacements[i].placement().init(heap, 0xFE, 1, 0))
            return false;
    }

    mValues = new (heap, 8, std::nothrow) s16[7];
    if (!mValues)
        return false;

    mNumValues = 7;
    for (u32 i = 0; i < mNumValues; ++i)
        mValues[i] = 0;

    if (!mNonAutoPlacementInfo.init(heap, 0))
        return false;

    if (!mRoadNpcRestStationMgr.initPlacementInfo(heap))
        return false;

    mThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub2));
    mThread->start();

    mState = 3;

    ksys::act::ActorSystem::instance()->setAutoPlacementCallbacks(
        &mInvoker3, mRoadNpcRestStationMgr.getGetPosByNameDelegate(), &mPreCalcDelegate);

    return true;
}

// NON_MATCHING: purely codegen differences. The value register allocation and instruction
// scheduling are laid out differently throughout, the early returns are ordered differently, and
// the compiler unrolls the held actor search loop.
bool AutoPlacementMgr::doSpawn(AutoPlacement* placement, u16 group_idx, s32 placement_type) {
    sead::SafeString actor_name;
    sead::Matrix34f mtx;
    sead::SafeString unit_name;
    s32 locator_type;
    s32 equip_limit;
    bool near_create;
    s32 spawn_count;
    bool is_mimicry;
    s32 equip_index;

    if (!placement->getActorToSpawn(actor_name, mtx, unit_name, locator_type, equip_limit,
                                    near_create, spawn_count, is_mimicry, equip_index))
        return false;

    const sead::Vector3f trans = mtx.getTranslation();

    if (actor_name.isEmpty())
        return false;

    if (spawnDragon(true, actor_name, mtx, placement))
        return false;

    mHeldActor = nullptr;
    if (placement->mNearFlag != 0xFF) {
        s32 idx = 0;
        while (mHeldActors[idx].mPlacement != nullptr) {
            if (++idx == 300)
                return false;
        }
        mHeldActor = &mHeldActors[idx];
    }

    sead::SafeString yi_name;

    if (placement_type == 0) {
        if (actor_name.findIndex("Enemy_Assassin") != -1) {
            if (!uking::act::selectYigaAssassinNameAndWeapon(actor_name, yi_name, false, nullptr))
                return false;
        }
    }

    if (spawn_count > 8)
        spawn_count = 8;

    mCurrentPlacement = placement;
    mHeldActorGroupIdx = group_idx;

    ksys::eco::AreaItemSet area_item_set;
    ksys::eco::AreaItem* area_item = nullptr;
    if (placement_type == 0)
        area_item = findEcoAreaItemAtPos(&area_item_set, trans, actor_name);

    if (spawn_count < 1)
        return true;

    for (s32 i = 0; i < spawn_count; ++i) {
        ksys::act::InstParamPack pack;

        if (placement_type == 0) {
            sead::FixedSafeString<64> equip[3];
            if (!yi_name.isEmpty()) {
                pack->add(yi_name, "EquipItem1");
            } else if (equip_limit < 0 || i < equip_limit) {
                s32 num;
                if (placement->mNearFlag == 0xFF)
                    num = pickRandomWeightedEntryByItemUse(area_item, placement->mItemUse);
                else
                    num = equip_index;

                splitCommaSeparatedNames(equip, area_item, num);

                if (ksys::act::hasTag(actor_name, 0x5F20E8B5)) {
                    if (!equip[0].isEmpty())
                        pack->add(equip[0], "CarryActorName");
                } else {
                    if (!equip[0].isEmpty())
                        pack->add(equip[0], "EquipItem1");
                    if (!equip[1].isEmpty())
                        pack->add(equip[1], "EquipItem2");
                    if (!equip[2].isEmpty())
                        pack->add(equip[2], "EquipItem3");
                }
            }
        }

        sead::FixedSafeString<64> ride_names[3];
        getRideHorseName(ride_names, unit_name);
        if (!ride_names[0].isEmpty())
            pack->add(ride_names[0], "RideHorseName");

        const f32 angle = sead::GlobalRandom::instance()->getF32() * 6.2831855f;
        if (placement->mNearFlag == 0xFF) {
            pack->add(true, "IsNearCreate");
        } else if (locator_type == -1) {
            mtx.makeRT(sead::Vector3f(0.0f, angle, 0.0f), trans);
        } else {
            pack->add(true, "IsLocatorCreate");
            if (locator_type == 1) {
                sead::Matrix34f rot;
                rot.makeR(sead::Vector3f(0.0f, angle, 0.0f));
                mtx = rot * mtx;
            }
        }

        pack->add(mtx, "@M");
        // Actor callbacks are stored as IDelegate1<BaseProc*>; the delegate is invoked with the
        // created actor, which is always an Actor.
        pack->add(reinterpret_cast<ksys::act::InstParamPack::ActorCallback*>(&mActorCreateCallback),
                  "@D");
        pack->add(0, "@RL");
        pack->add(near_create ? s32(group_idx) : 0, "NearCreateAppearID");
        if (is_mimicry)
            pack->add(true, "IsMimicry");

        mCurrentPlacement->mGroups[mHeldActorGroupIdx].mNumSpawned.fetchAdd(1);

        ksys::act::ActorCreator::instance()->requestCreateActor(
            actor_name.cstr(), ksys::act::BaseProcHeapMgr::instance()->getHeap(), &mHandles[i],
            &pack, nullptr, 0);
    }

    return true;
}

bool AutoPlacementMgr::auto9() {
    return mRefCount.load() > 0;
}

// NON_MATCHING: the handle array accesses are strength-reduced to a running pointer instead of
// being recomputed from the index, and register allocation and instruction scheduling differ.
void AutoPlacementMgr::updatePendingActorHandles() {
#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 8; ++i) {
        if (!mHandles[i].isAllocatedOrFailed())
            break;
        if (mHandles[i].isProcReady())
            continue;
        if (!mHandles[i].hasProcCreationFailed())
            return;
    }

    for (s32 i = 0; i < 8; ++i) {
        if (!mHandles[i].isAllocatedOrFailed())
            return;

        if (mHandles[i].isProcReady()) {
            auto* proc = mHandles[i].getProc();
            if (sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
                mHandles[i].releaseAndWakeProc();
                continue;
            }
        }

        if (mHandles[i].hasProcCreationFailed())
            mHandles[i].deleteProcIfFailed();
        else
            mHandles[i].deleteProc();

        if (mCurrentPlacement)
            mCurrentPlacement->mGroups[mHeldActorGroupIdx].mNumSpawned.fetchSub(1);
    }
}

bool AutoPlacementMgr::hasNearbyPlacedActorWithName(const sead::SafeString& name,
                                                    const sead::Vector3f& pos) {
    f32 distance = -1.0f;
    for (s32 i = 0; i < 9; ++i) {
        if (mAutoPlacements[i].hasNearbyPlacedActorWithNameInGroup(name, pos, distance))
            return true;
    }
    return false;
}

s32 AutoPlacementMgr::getFlowResourcePlacementType(s32 idx, bool is_near) {
    AutoPlacementFlowRes* res;
    if (is_near)
        res = AutoPlacementFlowMgr::instance()->getResource2(idx);
    else
        res = AutoPlacementFlowMgr::instance()->getResource1(idx);

    return res->placement_type;
}

// NON_MATCHING: the negated quest check is lowered to an invert-and-test pair instead of a single
// bit test.
bool AutoPlacementMgr::isSpawnTypeSuppressed(s32 idx, bool is_near) {
    const s8 placement_type = getFlowResourcePlacementType(idx, is_near);

    const bool quest_playing = act::isPlayingOneHitObliteratorQuest();
    if (placement_type == 0) {
        if (quest_playing)
            return true;
    }

    const s32 index = static_cast<u8>(placement_type) < 7 ? placement_type : 0;
    return mStopTimer[index] > 0;
}

bool AutoPlacementMgr::isPosInNonAutoPlacementArea(const sead::Vector3f& pos, s32 placement_type) {
    return mNonAutoPlacementInfo.isPosInAnyArea(pos, true, static_cast<u16>(1 << placement_type),
                                                placement_type == 0 ? &mInvoker4 : nullptr);
}

f32 queryStatisticsRateAtPos(const sead::Vector3f& pos, ksys::StatisticsMgr::Stats*& stats) {
    f32 rate = 0.0f;
    if (ksys::StatisticsMgr::instance()->query(&rate, 1, stats, &pos) == 0)
        return 0.0f;

    return rate;
}

f32 AutoPlacementMgr::queryWaterDepth(const sead::Vector3f& pos) {
    f32 depth = 0.0f;
    if (!ksys::StatisticsMgr::instance()->query(&depth, 1, mWaterDepthStats, &pos))
        return 0.0f;

    return depth * 50.0f;
}

f32 AutoPlacementMgr::queryWaterDistance(const sead::Vector3f& pos) {
    f32 distance = 0.0f;
    if (!ksys::StatisticsMgr::instance()->query(&distance, 1, mWaterDistanceStats, &pos))
        return 0.0f;

    return distance * 200.0f;
}

bool AutoPlacementMgr::isGridCellBitSetAtPos(const sead::Vector3f& pos) {
    u32 mask;
    if (!ksys::StatisticsMgr::instance()->queryImpl(reinterpret_cast<f32*>(&mask), 1,
                                                    mAutoPlacementForbidStats, &pos))
        return false;

    f32 x = 0.0f;
    if (sead::Mathf::abs(pos.x) > 1.1920929e-06f)
        x = pos.x / 5.0f;

    f32 z = 0.0f;
    if (sead::Mathf::abs(pos.z) > 1.1920929e-06f)
        z = pos.z / 5.0f;

    const u32 cell_x = static_cast<u32>((x - static_cast<f32>(sead::Mathf::floor(x))) * 5.0f);
    const u32 cell_z = static_cast<u32>((z - static_cast<f32>(sead::Mathf::floor(z))) * 5.0f);

    return (mask & (1u << (cell_z * 5 + cell_x))) != 0;
}

bool AutoPlacementMgr::isNonAutoPlacement(const sead::Vector3f& pos,
                                          bool check_one_hit_obliterator) {
    if (check_one_hit_obliterator) {
        // The original invokes the quest check unconditionally; its result is not used here.
        act::isPlayingOneHitObliteratorQuest();
        if (mStopTimer[6] > 0)
            return true;
    }

    return mNonAutoPlacementInfo.isPosInAnyArea(pos, true, 0x40, nullptr);
}

// NON_MATCHING: the compiler strength-reduces the placement array index into a running pointer,
// reloads the radar manager for the target check instead of reusing the loaded pointer, and lays
// out the loops differently; the values and control flow are identical.
PlacementGroup* AutoPlacementMgr::findNearestSpawnableEntry(sead::Vector3f* out_pos,
                                                            f32* out_distance,
                                                            const sead::SafeString& name,
                                                            const sead::Vector3f& pos) {
    PlacementGroup* result = nullptr;

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 9; ++i) {
        if (RadarMgr::instance()->isPaused() || RadarMgr::instance()->hasSearchTarget())
            return nullptr;

        if (PlacementGroup* entry =
                mAutoPlacements[i].findNearestSpawnableEntry(out_pos, out_distance, name, pos))
            result = entry;
    }

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 32; ++i) {
        if (RadarMgr::instance()->isPaused() || RadarMgr::instance()->hasSearchTarget())
            return nullptr;

        if (PlacementGroup* entry = mNearbyPlacements[i].placement().findNearestSpawnableEntry(
                out_pos, out_distance, name, pos))
            result = entry;
    }

    return result;
}

void AutoPlacementMgr::changeStopCount(s32 idx, bool increment) {
    const s32 index = static_cast<u32>(idx) < 7 ? idx : 0;

    if (increment) {
        mStopCount[index].fetchAdd(1);
        mStopTimer[index] = 5;
    } else {
        mStopCount[index].fetchSub(1);
        static_cast<void>(mStopCount[index].load());
    }
}

// NON_MATCHING: the compiler strength-reduces the nearby placement index into a running pointer,
// canonicalises the is_box flag with an extra mask and lays out the free-slot select differently.
bool AutoPlacementMgr::addCreator(ksys::act::Actor* actor, const sead::SafeString& actor_name,
                                  s32 count, bool is_box) {
    if (static_cast<u32>(count - 1) > 0x7FFE)
        return false;

    mCS.lock();

    NearbyPlacement* slot = nullptr;
    bool already_present = false;
    for (s32 i = 0; i < 32; ++i) {
        NearbyPlacement& np = mNearbyPlacements[i];
        if (np.mActor == actor) {
            already_present = true;
            break;
        }

        if (!np.mActor && !np.mbActive && !slot)
            slot = &np;
    }

    bool success = false;
    if (!already_present && slot) {
        slot->mActor = actor;
        slot->mMtx = actor->getMtx();
        slot->mScale = actor->getScale();
        slot->mName = actor_name;
        slot->mIsBox = is_box;
        slot->mSpawnCount = static_cast<s16>(count);
        slot->mbActive = 1;
        mbNeedsNearbyPlacementRebuild = 1;
        success = true;
    }

    mCS.unlock();
    return success;
}

// NON_MATCHING: the compiler strength-reduces the nearby placement index into a running pointer and
// lays out the loop counter differently.
void AutoPlacementMgr::removeCreator(ksys::act::Actor* actor) {
    mCS.lock();

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 32; ++i) {
        NearbyPlacement& np = mNearbyPlacements[i];
        if (np.mActor == actor) {
            np.mActor = nullptr;
            mbNeedsNearbyPlacementRebuild = 1;
            break;
        }
    }

    mCS.unlock();
}

// NON_MATCHING: register allocation and instruction scheduling differ, and the mValues bounds
// clamp is lowered to an index select instead of a pointer select.
bool AutoPlacementMgr::prepareSpawn(AutoPlacement* placement) {
    const u8 near_flag = placement->mNearFlag;

    if (!placement->stepSpawnState())
        return false;

    const s32 idx = placement->getCurrentPlacementType();
    if (idx < 0) {
        if (near_flag != 0xFF)
            return false;

        mValues[static_cast<u32>(idx) < mNumValues ? static_cast<u32>(idx) : 0] = 0;
        return false;
    }

    AutoPlacementFlowRes* res;
    s8 placement_type;
    if (near_flag == 0xFF) {
        placement_type = AutoPlacementFlowMgr::instance()->getResource2(idx)->placement_type;
        res = AutoPlacementFlowMgr::instance()->getResource2(idx);
    } else {
        placement_type = AutoPlacementFlowMgr::instance()->getResource1(idx)->placement_type;
        res = AutoPlacementFlowMgr::instance()->getResource1(idx);
    }

    const s32 group_idx = placement->placeGroup(res);
    if (group_idx < 0) {
        placement->incrementGroup();
        return false;
    }

    if (near_flag == 0xFF) {
        s16& value = mValues[static_cast<u32>(idx) < mNumValues ? static_cast<u32>(idx) : 0];
        if (value < placement->mWaitFrames) {
            ++value;
            return false;
        }
    }

    if (!doSpawn(placement, static_cast<u16>(group_idx), placement_type))
        placement->incrementGroup();

    return true;
}

// NON_MATCHING: the value-clearing loop is not unrolled, the auto placement array accesses are
// strength-reduced, and register allocation and instruction scheduling differ.
void AutoPlacementMgr::cmd1() {
    mJobsQueued |= (mJobsQueued & 8) ? 0x10 : 8;

    mAutoPlacements[9].buildSpawnInfoList(mPlacementCellX, mPlacementCellY, false);

    for (u32 i = 0; i < mNumValues; ++i)
        mValues[i] = 0;

    s32 y = mPlacementCellY - 1;
    do {
        if (y >= 0 && y < 40) {
            s32 x = mPlacementCellX - 1;
            do {
                if (x >= 0 && x < 50) {
                    AutoPlacement* found = nullptr;
                    for (s32 i = 0; i < 9; ++i) {
                        AutoPlacement& p = mAutoPlacements[i];
                        if (p.mCellX == x && p.mCellY == y) {
                            // An exact cell match skips the rebuild entirely.
                            found = nullptr;
                            break;
                        }
                        if (!p.isCellNear(mPlacementCellX, mPlacementCellY))
                            found = &p;
                    }
                    if (found) {
                        found->buildSpawnInfoList(x, y, false);
                        mJobsQueued |= 4;
                    }
                }
            } while (x++ <= mPlacementCellX);
        }
    } while (y++ <= mPlacementCellY);
}

// NON_MATCHING: the nearby placement accesses are strength-reduced to a running pointer, the two
// clears of the state bytes are split into two stores instead of one, and register allocation and
// instruction scheduling differ.
void AutoPlacementMgr::cmd2_a() {
    mCS.lock();

    if (mbNeedsNearbyPlacementRebuild) {
        bool completed = true;
        for (s32 i = 0; i < 32; ++i) {
            if (mRefCount.load() > 0) {
                completed = false;
                break;
            }

            NearbyPlacement& np = mNearbyPlacements[i];
            if (!np.mActor) {
                np.placement().clearSpawnInfo();
                np.mbActive = 0;
                np.mbSpawnInfoSet = 0;
            } else if (!np.mbSpawnInfoSet) {
                np.placement().setSpawnInfo(np.mName, np.mSpawnCount);
                np.mbSpawnInfoSet = 1;
            }
        }

        if (completed)
            mbNeedsNearbyPlacementRebuild = 0;
    }

    mCS.unlock();
}

// NON_MATCHING: the random offset is kept in different registers and loop strength reduction
// replaces the indexed nearby placement accesses with running pointers; register allocation and
// instruction scheduling differ.
void AutoPlacementMgr::cmd2_b() {
    for (s32 i = 0; i < 9; ++i) {
        if (mRefCount.load() > 0)
            return;

        AutoPlacement& p = mAutoPlacements[i];
        if (p.mState == 0) {
            if (p.stepRandomPosRaycast(nullptr))
                p.startFlowForNextEntry();
        }

        if (mRefCount.load() > 0)
            return;
        sead::Thread::yield();
    }

    if (mAutoPlacements[9].mState == 0) {
        if (mAutoPlacements[9].stepRandomPosRaycast(nullptr))
            mAutoPlacements[9].startFlowForNextEntry();
    }

    for (s32 i = 0; i < 32; ++i) {
        if (mRefCount.load() > 0)
            return;

        NearbyPlacement& np = mNearbyPlacements[i];
        if (np.mbSpawnInfoSet && np.placement().mState == 0) {
            sead::GlobalRandom* rng = sead::GlobalRandom::instance();

            sead::Vector3f offset;
            offset.x = np.mScale.x * rng->getF32() *
                       static_cast<f32>(static_cast<s32>(rng->getU32() & 2) - 1);
            offset.z = np.mScale.z * rng->getF32() *
                       static_cast<f32>(static_cast<s32>(rng->getU32() & 2) - 1);
            offset.y = 0.0f;

            if (np.mIsBox == 0) {
                const f32 radius = np.mScale.x;
                const f32 dist2 = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
                if (dist2 > radius * radius) {
                    const f32 factor = radius * rng->getF32();
                    const f32 length = offset.length();
                    if (length > 0.0f)
                        offset.multScalar(factor / length);
                }
            }

            offset.mul(np.mMtx);
            if (np.placement().stepRandomPosRaycast(&offset))
                np.placement().startFlowForNextEntry();
        }

        if (mRefCount.load() > 0)
            return;
        sead::Thread::yield();
    }
}

// NON_MATCHING: loop strength reduction replaces the indexed nearby placement accesses with
// running pointers, the loop counter form differs, and register allocation and instruction
// scheduling differ.
void AutoPlacementMgr::cmd2_c() {
    if (mHandles[0].isAllocatedOrFailed() || mbUpdatingPendingActorHandles)
        return;

    if (mSpawnCooldown == 0)
        return;

    if (ksys::act::ActorSystem::instance()->getEventFlags() & 1)
        return;

    if ((mJobsQueued & 0x10) && prepareSpawn(&mAutoPlacements[9]))
        return;

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 32; ++i) {
        if (mRefCount.load() > 0)
            return;

        NearbyPlacement& np = mNearbyPlacements[i];
        if (np.mbActive && prepareSpawn(&np.placement()))
            return;

        if (mRefCount.load() > 0)
            return;
        sead::Thread::yield();
    }

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 9; ++i) {
        if (mRefCount.load() > 0)
            return;

        if (prepareSpawn(&mAutoPlacements[i]))
            return;

        if (mRefCount.load() > 0)
            return;
        sead::Thread::yield();
    }
}

// NON_MATCHING: the player position components are kept in floating-point registers instead of
// being spilled as raw words, the message value is computed with a different bit expression, and
// register allocation and instruction scheduling differ.
void AutoPlacementMgr::calc() {
    auto* actor_debug = ksys::act::ActorDebug::instance();
    if (actor_debug && !actor_debug->hasFlag(ksys::act::ActorDebug::Flag::EnableAutoPlacement))
        return;

    if (mRefCount.load() > 0)
        return;

    if (!mThread)
        return;

    auto* player_info = uking::act::PlayerInfo::instance();
    if (!player_info)
        return;

    auto* player = player_info->getPlayer();
    if (!player)
        return;

    const sead::Vector3f pos = player->getMtx().getTranslation();

    auto* framework = ksys::frm::Framework::instance();
    if (framework) {
        if (framework->getFrameRate() >= 101.8f) {
            if (mSpawnCooldown != 0)
                --mSpawnCooldown;
        } else {
            mSpawnCooldown = 30;
        }
    }

    if (ksys::act::BaseProcMgr::instance()->getMode() == ksys::act::BaseProcMgr::Mode::Unpause)
        return;

    for (u32 i = 0; i < 7; ++i) {
        if (mStopCount[i].load() == 0 && mStopTimer[i] > 0)
            --mStopTimer[i];
    }

    if (mState.load() & 1) {
        const bool updated = mHandles[0].isAllocatedOrFailed();
        if (updated)
            updatePendingActorHandles();
        mbUpdatingPendingActorHandles = updated;

        const s32 cell_x_raw = static_cast<s32>((pos.x + 5000.0f) / 200.0f);
        const s32 cell_y_raw = static_cast<s32>((pos.z + 4000.0f) / 200.0f);
        mCell = pos;
        const s32 cell_x = sead::Mathi::clamp(cell_x_raw, 0, 49);
        const s32 cell_y = sead::Mathi::clamp(cell_y_raw, 0, 39);

        mState.fetchAnd(~1u);

        if (cell_x == mPlacementCellX && cell_y == mPlacementCellY) {
            if (!mThread->sendMessage((mJobsQueued & 4) ? 4 : 2,
                                      sead::MessageQueue::BlockType::NonBlocking))
                mState.fetchOr(1);
        } else {
            mPlacementCellX = static_cast<u8>(cell_x);
            mPlacementCellY = static_cast<u8>(cell_y);
            if (!mThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking))
                mState.fetchOr(1);
        }
    }

    mRoadNpcRestStationMgr.calc();
    if (mState.load() & 2) {
        if (mRoadNpcRestStationMgr.isCreating()) {
            mRoadNpcRestStationMgr.updateCreate();
            return;
        }

        mPrevCell = pos;
        mState.fetchAnd(~2u);
        if (!mThread->sendMessage(5, sead::MessageQueue::BlockType::NonBlocking))
            mState.fetchOr(2);
    }
}

}  // namespace uking
