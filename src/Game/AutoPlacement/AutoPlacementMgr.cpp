#include "Game/AutoPlacement/AutoPlacementMgr.h"

#include <new>
#include <thread/seadDelegateThread.h>
#include <thread/seadThreadUtil.h>

#include <random/seadGlobalRandom.h>
#include "Game/AutoPlacement/AutoPlacement.h"
#include "Game/AutoPlacement/AutoPlacementUtil.h"
#include "Game/GameConfig.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(AutoPlacementMgr)

// NON_MATCHING: the held actor array is initialised with individual stores instead of a bulk
// zeroing, and the member initialisers are ordered/scheduled differently.
AutoPlacementMgr::AutoPlacementMgr() = default;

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
        if (!mPlacement->sub_7100650144(&mPlacement->mGroups[mGroupIdx], false))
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
    if (area->mUnk14 || (0x41 & ~area->mFlags))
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
        if (!mAutoPlacements[i].sub_710064CBFC(heap, i, 0x40, 0x100))
            return false;
    }

    if (!mAutoPlacements[9].sub_710064CBFC(heap, 0xFF, 0x40, 0))
        return false;

    for (s32 i = 0; i < 32; ++i) {
        mNearbyPlacements[i].mFlag = 0;
        mNearbyPlacements[i].mIndex = 0;
        if (!mNearbyPlacements[i].placement().sub_710064CBFC(heap, 0xFE, 1, 0))
            return false;
    }

    mValues = new (heap, 8, std::nothrow) u16[7];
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

}  // namespace uking
