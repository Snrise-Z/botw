#include "Game/RadarMgr.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadMessageQueue.h>
#include <thread/seadThreadUtil.h>

#include "Game/Actor/Player/actIPlayer.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/System/physPhysicsMemSys.h"
#include "KingSystem/Terrain/teraSystem.h"

namespace uking {
namespace {
SEAD_ENUM(DungeonEntrance, DgnObj_DungeonEntrance_A_01, DgnObj_DLC_ChampionsDungeonEntrance_A_01)
}  // namespace

// NON_MATCHING: the loads and stores that copy the object's position into the temporary argument
// are ordered differently (the vertical component is copied before the other two); the values and
// the rest of the logic are identical.
bool radarMgrShouldSkipObject(ksys::map::Object* object, bool flag) {
    if (!flag && object->checkTraverseFlags())
        return true;

    if (object->shouldSkipSpawn_(false))
        return true;

    if (auto* link_data = object->getLinkData();
        link_data != nullptr && link_data->shouldSkipRadar())
        return true;

    if (object->getFlags0().isOn(ksys::map::Object::Flag0::ResetPending))
        return true;

    if (object->checkCreateOrDeleteLinkObjRevival() &&
        !object->getFlags().isOn(ksys::map::Object::Flag::ActorCreated))
        return true;

    if (object->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalForUsed))
        return true;

    if (object->getProc() == nullptr &&
        object->getFlags0().isOn(ksys::map::Object::Flag0::ActorSpawned))
        return true;

    if (flag)
        return false;

    ksys::act::InfoData::InvalidLifeConditions info;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getInvalidLifeConditions(object->getUnitConfigName(), info);
    const sead::Vector3f pos = object->getTranslate();
    return info.containsCurrentTimeOrWeather(pos);
}

// NON_MATCHING: the inlined RadarMgr constructor schedules and merges the initialisation of
// adjacent members differently (several neighbouring fields are covered by wider, partially
// overlapping stores and the stores are ordered differently). Every field offset and value is
// identical; the size only differs because of this store scheduling.
SEAD_SINGLETON_DISPOSER_IMPL(RadarMgr)

// NON_MATCHING: the compiler materialises the arguments of findNearestSpawnableEntry in a
// different order; the argument values and all other instructions are identical.
void RadarMgr::threadFn(sead::Thread* thread, sead::MessageQueue::Element msg) {
    if (msg == 1) {
        f32 distance = threadFnCmd1();
        if (!ksys::tera::checkTeraSystemStatus() && !mSearchTargetName.isEmpty()) {
            if (auto* mgr = AutoPlacementMgr::instance()) {
                mTargetEntry = mgr->findNearestSpawnableEntry(&mTargetEntryPos, &distance,
                                                              mSearchTargetName, mPlayerPos);
                if (mTargetEntry) {
                    mTargetObject = nullptr;
                    mGroupId = 0xff;
                    mGroupSubId = 0xff;
                }
            }
        }
        mSearchQueued = true;
    } else if (msg == 2) {
        threadFnCmd2ReviveRandom();
        mReviveQueued = true;
    }
}

bool RadarMgr::invoked2(s32 cmd) {
    if (cmd == 0) {
        mPauseCount.fetchAdd(1);
        return true;
    }

    if (cmd == 2) {
        const s32 old = mPauseCount.fetchSub(1);
        if (old == 0)
            mPauseCount = 0;
        return old == 1;
    }

    if (!mThread)
        return true;

    if (mPauseCount.load() < 1)
        return true;

    if (!mSearchQueued)
        return false;

    return mReviveQueued;
}

void RadarMgr::invoked3(void* range_start, void* range_end) {
    if (range_start <= mTargetObject && mTargetObject < range_end)
        mTargetObject = nullptr;
}

bool RadarMgr::isPaused() const {
    return mPauseCount > 0;
}

void RadarMgr::stopThread() {
    if (mSearchQueued)
        static_cast<void>(mReviveQueued);

    if (mThread) {
        mThread->quitAndDestroySingleThread(false);
        ksys::phys::PhysicsMemSys::instance()->destroyThread(mThread, false);
        delete mThread;
        mThread = nullptr;
    }

    ksys::act::ActorSystem::instance()->setRadarMgrCallbacks(nullptr, nullptr);
}

RadarMgr::~RadarMgr() {
    stopThread();
}

// NON_MATCHING: when inlining setRadarMgrCallbacks the compiler materialises both callback
// addresses before the first store rather than computing each one right before its store. The
// stores, offsets and values are otherwise identical.
bool RadarMgr::init(sead::Heap* heap) {
    mThread = new (heap, 8) sead::DelegateThread(
        "RadarMgr", &mThreadDelegate, heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(21),
        sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x10000, 0x20);

    if (!mThread)
        return false;

    ksys::act::ActorSystem::instance()->setRadarMgrCallbacks(&mInvoked2Delegate,
                                                             &mInvoked3Delegate);
    mThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub2));
    mThread->start();

    return true;
}

void RadarMgr::setSearchTargetName(const sead::SafeString& name) {
    if (mNextSearchTargetName.isEqual(name))
        return;

    mNextSearchTargetName = name;

    mHasSearchTarget = true;
    mTargetDistance = sead::Mathf::maxNumber();
    mSearching = false;
}

// NON_MATCHING: purely codegen differences. The compiler stores the initial mTargetChanged flag
// later, merges two adjacent stores of mTargetDir, lays the target-identity branches out so that
// it branches to the shared store instead of falling through, and uses the opposite conditional
// when selecting the previous target object/actor. Every field, value and control-flow decision is
// identical.
void RadarMgr::updateTargetInfo(bool moved) {
    mTargetDistance = sead::Mathf::maxNumber();
    mTargetChanged = false;

    if (mHasSearchTarget) {
        mSearching = false;
        mSearchTimer = 60;
        return;
    }

    if (!mSearching)
        return;

    uking::act::IPlayer* iplayer = ksys::act::ActorSystem::instance()->getPlayerIPlayer();
    if (!iplayer)
        return;

    ksys::act::Actor* player = iplayer->getPlayer();
    if (!player)
        return;

    sead::Vector3f player_pos = player->getMtx().getTranslation();
    player_pos.y += 2.0f;
    mTargetDir = mSearchPos - player_pos;

    const f32 length = sead::Mathf::sqrt(mTargetDir.x * mTargetDir.x + mTargetDir.y * mTargetDir.y +
                                         mTargetDir.z * mTargetDir.z);
    if (length > 0.0f) {
        const f32 inv = 1.0f / length;
        mTargetDir.x *= inv;
        mTargetDir.y *= inv;
        mTargetDir.z *= inv;
    }
    mTargetDistance = sead::Mathf::clampMin(length - 2.0f, 0.0f);
    ksys::act::Actor* proc =
        sead::DynamicCast<ksys::act::Actor>(mTargetProc.getProc(nullptr, nullptr));
    if (!moved)
        return;

    if (proc) {
        if (mTargetProcPtr) {
            mTargetChanged = (mTargetProcPtr != proc);
        } else if (mPrevTargetEntry) {
            mTargetChanged = true;
        } else if (mPrevTargetObject) {
            mTargetChanged = (proc->getMapObject() != mPrevTargetObject);
        }
    } else {
        if (mTargetEntry) {
            mTargetChanged = mTargetProcPtr || (mTargetEntry != mPrevTargetEntry);
        } else if (mTargetObject) {
            const void* prev = mTargetProcPtr ? static_cast<const void*>(mPrevTargetActorObject) :
                                                static_cast<const void*>(mPrevTargetObject);
            mTargetChanged = (prev != mTargetObject);
        }
    }
}

bool RadarMgr::isSameGroupAsTargetName(ksys::map::Object* object, const sead::SafeString& name,
                                       sead::Vector3f* out) {
    sead::SafeString group_name;
    ksys::act::getSameGroupActorName(&group_name, name);
    return mSearchTargetName.isEqual(group_name);
}

// NON_MATCHING: purely codegen differences. The loop was written with the enum's iterator so that
// clang keeps the inlined SEAD_ENUM out-of-range guard (the null fallback and the clamping
// increment); only the inlined text table initialisation is scheduled and register-allocated
// differently and the static table addresses are materialised separately instead of from a single
// base register, so the stack frame ends up 16 bytes smaller. Every value, field offset and
// control-flow decision is identical.
bool RadarMgr::isDungeonEntrance(ksys::map::Object* object, const sead::SafeString& name,
                                 sead::Vector3f* out) {
    const sead::SafeString unit_config_name = object->getUnitConfigName();
    for (auto it = DungeonEntrance::begin(), it_end = DungeonEntrance::end(); it != it_end; ++it) {
        if (unit_config_name.isEqual((*it).text())) {
            sead::Vector3f found_pos;
            bool found = false;
            if (!ui::findNearestMapIconType2Or2B(object->getTranslate(), &found_pos, &found,
                                                 5.0f)) {
                *out = found_pos;
                return true;
            }
        }
    }
    return false;
}

}  // namespace uking
