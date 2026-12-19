#include "KingSystem/Map/mapPlacementMgr.h"
#include <cmath>
#include <thread/seadThreadUtil.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcCreateTask.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actClusteredRenderer.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actVillagerMgr.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Graphics/gfxFarModelCullMgr.h"
#include "KingSystem/Graphics/gfxMassRenderer.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Map/mapPlacementTree.h"
#include "KingSystem/Physics/System/physPhysicsMemSys.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/GameToolBase.h"
#include "KingSystem/System/VFR.h"

namespace ksys::map {

/// No-op debug validation hook.
void nullsub_3745(void* mgr, MapProperties* map_props);

namespace {
/// Splits a comma separated list of unit config names into tokens. The original inlines this at
/// every call site, so force it to be inlined here as well.
__attribute__((always_inline)) u8 parseNameList(sead::SafeArray<sead::FixedSafeString<64>, 32>& out,
                                                const sead::SafeString& names) {
    u8 count = 0;
    const sead::SafeString delimiter(",");
    const auto end = names.tokenEnd(delimiter);
    for (auto it = names.tokenBegin(delimiter); it != end; ++it) {
        it.get(&out[count]);
        ++count;
    }
    return count;
}
}  // namespace

/// Set by the stage code; only used to inform the debug manager about the new map properties.
extern void* sSomeStageGlobal;

SEAD_SINGLETON_DISPOSER_IMPL(PlacementMgr)

PlacementMgr::PlacementMgr()
    : mThreadParams(this, &PlacementMgr::threadFn), mInvoker(this, &PlacementMgr::invoked1),
      mInvoker2(this, &PlacementMgr::invoked2) {}

PlacementMgr::~PlacementMgr() {
    mThreadHeap->destroy();
    mDynamicHeap->destroy();
    mVillagerHeap->destroy();
    mTraverseResultHeap->destroy();
}

void PlacementMgr::releaseTree() {
    if (mPlacementTree != nullptr)
        delete mPlacementTree;
    mPlacementTree = nullptr;
}

void PlacementMgr::calcMapCellFromPosition(const sead::Vector3f* pos, MapCell* cell) {
    const f32 x = pos->x + 5000.0f;
    const f32 z = pos->z + 4000.0f;
    const s32 column = static_cast<s32>(x / 1000.0f);
    const s32 row = static_cast<s32>(z / 1000.0f);
    cell->column = column;
    cell->row = row;
    cell->offsetX = x - static_cast<f32>(column * 1000);
    cell->offsetZ = z - static_cast<f32>(row * 1000);
}

void PlacementMgr::removeUnusedStaticActors() {
    auto* ac = act::ActorCreator::instance();
    const auto loc = sead::makeScopedLock(ac->getCS());
    for (s32 i = mNumStaticObjs; i < static_cast<s32>(mPlacementActors->getNumStaticObjs()); ++i) {
        auto* obj = mPlacementActors->getStaticObj_2(i);
        obj->getActorFlags8().makeAllZero();

        auto& list = ac->getActorList();
        for (auto it = list.begin(); it != list.end(); ++it) {
            auto& node = *it;
            if (node.getMapObject() == obj)
                node.deleteLater(act::BaseProc::DeleteReason::Normal);
        }
    }
}

bool PlacementMgr::unloadStaticMaps() {
    if (mStaticMapUnloadTimer == 0)
        return false;

    if (mStaticMapUnloadTimer > 0x1e) {
        if (mFlags.isOn(MgrFlag::ThreadBusy))
            return true;

        for (s32 i = 0; i < 0x40; ++i)
            mPlacementMapMgr->mMaps[i + mPlacementMapMgr->mNumMaps].unloadStaticMubin();

        mPlacementActors->setNumInUseForStaticGroup(mNumStaticObjs);
        mPlacementTree->resetPlacementObjPtrs();

        const s32 num_in_use = mPlacementActors->getStaticNumInUse();
        for (s32 i = 0; i < num_in_use; ++i) {
            auto* obj = mPlacementActors->getStaticObj_1(i);
            if (obj != nullptr)
                mPlacementTree->calledForPlaceActor1(obj);
        }

        mStaticMapUnloadTimer = 0;
        return true;
    }

    mFlags.set(MgrFlag::TreeReady);
    ++mStaticMapUnloadTimer;
    removeUnusedStaticActors();
    return false;
}

void PlacementMgr::resetRemovalState() {
    mRemovalState = 0;
}

// NON_MATCHING
void PlacementMgr::initClusteredRenderer() {
    if (mThread != nullptr && mClusteredRenderer == nullptr)
        return;
    if (mThreadHeap == nullptr)
        return;

    mFlags.reset(MgrFlag::PhysicsJobsRan);
    mThread = new (mThreadHeap)
        sead::DelegateThread("PlacementMgr", &mThreadParams, mThreadHeap,
                             sead::ThreadUtil::ConvertPrioritySeadToPlatform(0x14),
                             sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x100000, 0x20);
    mRequestedMsg = 0;
    sead::CoreIdMask mask{sead::CoreId::cSub4};
    mThread->setAffinity(mask);
    mThread->start();
    mFlags.reset(MgrFlag::Paused);

    if (mClusteredRenderer != nullptr) {
        mClusteredRenderer->startThread();
    }
}

void PlacementMgr::clusteredRendererRequestDraw() {
    if (mClusteredRenderer == nullptr)
        return;

    using Flag = act::ClusteredRenderer::Flag;

    // The renderer only forwards a draw request to its model while DrawRequestEnabled is set, so
    // clear the bit if needed to keep its draw counters in sync without requesting a draw.
    if ((mClusteredRenderer->mFlags & u32(Flag::DrawRequestEnabled)) == 0) {
        mClusteredRenderer->requestDraw();
        return;
    }

    mClusteredRenderer->mFlags &= ~u32(Flag::DrawRequestEnabled);
    mClusteredRenderer->requestDraw();
    mClusteredRenderer->mFlags |= u32(Flag::DrawRequestEnabled);
}

void PlacementMgr::auto0() {
    if (mThread == nullptr)
        return;
    mFlags.set(MgrFlag::Paused);
    mCounter = 0;
}

void PlacementMgr::printDebugInfo() {
    if (!sFlags.isOn(MgrStaticFlags::debug))
        return;

    // Actor info:%d (loaded:%d) Instance:%d
    sead::FormatFixedSafeString<128> s1("アクタ情報:%d（ロード済み:%d) インスタンス:%d",
                                        mPlacementActors->mActorDataMapSize, mLoadedActorCount,
                                        mPlacementActors->getNumStaticObjs());
    // Traverse result pre-actor:%d actor:%d
    sead::FormatFixedSafeString<128> s2("トラバース結果  pre-actor:%d actor:%d",
                                        mTraverseResults[mTraverseResultIdx].pre_actors.size(),
                                        mTraverseResults[mTraverseResultIdx].actors.size());
    // Memory preActor:%dk info:%dk result:%dk mass:%dk clustered:%d
    sead::FormatFixedSafeString<128> s3(
        "メモリ preActor:%dk info:%dk result:%dk mass:%dk clustered:%dk", 40468, 2437, 87,
        mMassMemoryUsage / 1024, mClusteredMemoryUsage / 1024);
    // Dynamic heap remaining:%dk
    sead::FormatFixedSafeString<128> s4("動的ヒープ残り:%dk",
                                        u32(mDynamicHeap->getFreeSize() / 1024));
}

void PlacementMgr::incrementCounter() {
    mCounter++;
}

void PlacementMgr::setThreadSuspended(bool suspended) {
    sFlags.change(MgrStaticFlags::ThreadSuspended, suspended);
}

void PlacementMgr::updateTimeDivisionFlags(bool is_night) {
    if (!is_night) {
        mFlags.reset(MgrFlag::NightTime);
        return;
    }

    if (mFlags.isOff(MgrFlag::NightTime))
        mFlags.set(MgrFlag::TreeReady);
    mFlags.set(MgrFlag::NightTime);
}

void PlacementMgr::stubbed() {}

void PlacementMgr::disableObjStaticCompound(Object* obj) {
    if (obj->getFlags0().isOff(Object::Flag0::StaticCompoundInstanceEnabled))
        return;

    if (auto* map = mPlacementMapMgr->getMap(obj->getIdx()))
        map->setStaticCompoundInstanceEnabled(obj, false);
}

void PlacementMgr::disableObjStaticCompound_0(Object* obj) {
    if (obj->getFlags0().isOn(Object::Flag0::StaticCompoundInstanceEnabled))
        return;
    if (obj->getStaticCompoundActorId() < 0)
        return;
    if (mPlacementActors->mActorData[obj->getActorDataIdx()].mFlags.isOffBit(
            ActorData::Flag::MapConstActive))
        return;

    if (auto* map = mPlacementMapMgr->getMap(obj->getIdx()))
        map->setStaticCompoundInstanceEnabled(obj, true);
}

RailConnectablePoint* PlacementMgr::findNearestRailPoint(const sead::Vector3f& pos, s32 max_ring_x,
                                                         s32 max_ring_z) {
    return mPlacement18->findNearestRailPoint(pos, max_ring_x, max_ring_z);
}

Rail* PlacementMgr::findRailByUniqueName(const sead::SafeString& name, const sead::Vector3f& pos) {
    return mPlacement18->findRailByUniqueName(name, pos);
}

RailPoint* PlacementMgr::findRandomRailPointForRouteId(const sead::SafeString& route_id) {
    return mPlacement18->findRandomRailPointForRouteId(route_id);
}

RailPoint* PlacementMgr::findRailPointForCheckPointName(const sead::SafeString& name) {
    return mPlacement18->findRailPointForCheckPointName(name);
}

void PlacementMgr::addDeletedActorObject(Object* obj) {
    mPlacementActors->addDeletedActorObject(obj);
}

bool PlacementMgr::isStaticCompoundReady(const sead::Vector3f* pos, bool check) {
    mStaticCompoundCheckPos = *pos;
    return mPlacementMapMgr->isDynamicLoadedAtPosition(*pos, check);
}

void PlacementMgr::loadModel(ActorData* data) {
    act::InfoData::ModelInfo model_info;
    act::InfoData::instance()->getModelInfo(data->mActorName.cstr(), model_info);

    if (model_info.bfres != nullptr) {
        sead::FixedSafeString<64> path;
        path.format("Model/%s.bfres", model_info.bfres);

        data->mScale = model_info.baseScale;

        ksys::res::LoadRequest req;
        req.mRequester = "PlacementMgr";
        req.mIsOnDemandLoad = true;
        req.mHasHandle = true;
        data->mResDerived.requestLoad(path, &req, nullptr);
    }

    data->mFlags.setBit(ActorData::Flag::ModelLoadRequested);
}

void PlacementMgr::x() {
    if (mFlags.isOn(MgrFlag::Paused))
        return;

    mPlacementActors->updateDeletedActorObjects();
    mIntTime++;

    f32 last_time = mTime;
    auto* vfr = VFR::instance();
    mTime += vfr->getDeltaFrame();
    mTimeUpdated = s32(last_time) != s32(mTime);
}

void PlacementMgr::auto5() {
    mFlags.set(MgrFlag::TreeReady);
}

void PlacementMgr::auto16() {
    mFlags.set(MgrFlag::DynamicMapLoaded);
    mFlags.set(MgrFlag::RequestMassRendererSetup);
    mFlags.set(MgrFlag::RequestMassRendererUpdate);
}

s32 PlacementMgr::getMassRendererDrawIndex() const {
    return mMassRenderer->mDrawIndex;
}

f32 PlacementMgr::getDispDistanceComplex(Object* obj) {
    if (obj == nullptr)
        return 30.0f;

    return obj->getDispDistanceComplex();
}

f32 PlacementMgr::getDeleteDistance(Object* obj) {
    return obj->getDispDistance(true, false) + 10.0f;
}

f32 PlacementMgr::getLoadDistancePlus10(Object* obj) {
    return obj->getLoadDistance(true) + 10.0f;
}

const char* PlacementMgr::getEntryUnitConfigName(Object* obj) {
    return obj->getUnitConfigNameFromByaml();
}

bool PlacementMgr::wasNotVisitedByTraverse(const Object* obj) const {
    return obj->getId() != mNextObjectId;
}

bool PlacementMgr::isStaticCompoundRegistrationSkipped(const Object* obj) const {
    return obj->getFlags0().isOn(Object::Flag0::SkipStaticCompound);
}

void PlacementMgr::insertTraverseResultPreActor(Object* obj) {
    mTraverseResults[0].pre_actors.pushBack(obj);
    mTraverseResults[1].pre_actors.pushBack(obj);
}

bool PlacementMgr::someFlagCheck() const {
    if (mFlags.isOn(MgrFlag::DynamicMapRenderPending))
        return true;
    return mFlags.isOn(MgrFlag::DynamicMapLoaded);
}

void PlacementMgr::loadAllPreactors(const sead::Vector3f* pos, bool wait) {
    sead::Vector3f clamped = *pos;
    clamped.x = sead::Mathf::clamp(clamped.x, -4999.0f, 4999.0f);
    clamped.z = sead::Mathf::clamp(clamped.z, -3999.0f, 3999.0f);

    mCameraPos = clamped;
    mFlags.set(MgrFlag::StagePositionSet);

    const s32 index =
        mPlacementTree->calcIndexFromPosition(clamped, mPlacementTree->mBuffer.size() - 1);

    const s32 cell_id = (static_cast<s32>(clamped.x) / 2) * 10000 + static_cast<s32>(clamped.z) / 2;
    if (cell_id != mLastCellId || sead::Mathf::abs(mLastCellY - clamped.y) > 2.0f) {
        mLastCellId = cell_id;
        mLastCellY = clamped.y;
    }

    mCachedTraverseTreeIndex = index;
    mPlacementActors->mAreaMgr->weirdSetup(*pos);

    const s32 msg = wait ? 3 : 4;
    mRequestedMsg |= static_cast<u16>(1 << msg);
    mThread->sendMessage(msg, sead::MessageQueue::BlockType::NonBlocking);

    mFlags.set(MgrFlag::LoadingMaps);
}

void PlacementMgr::threadHandleChecksAndDirectActorGen(s32 idx) {
    if (mFlags.isOff(MgrFlag::KeepPreActors)) {
        mJobType = 9;
        mPlacementActors->threadFn_x2_a(mPlayerPos, &mTraverseResults[idx].pre_actors);
        mPrevPlayerPos = mPlayerPos;
    }

    if (mFlags.isOff(MgrFlag::LoadingMaps)) {
        mJobType = 8;
        act::BaseProcMgr::instance()->removeInitializerTasksIf(mInvoker);
        mPlacementActors->threadSpawnGenGroupActors(mCameraPos, &mTraverseResults[idx].actors);

        const f32 dx = mPrevCameraPos.x - mCameraPos.x;
        const f32 dz = mPrevCameraPos.z - mCameraPos.z;
        mDeltaCameraDistance = std::sqrt(dx * dx + dz * dz);
        mPrevCameraPos = mCameraPos;
    }

    if (mStatus == Status::WaitingForDirectActorGen)
        mStatus = Status::Idle;

    if (mLoadState == 3)
        mLoadState = 4;
}

// NON_MATCHING: instruction scheduling and basic-block layout differ throughout; the same
// messages are dispatched, the same traversals are run and the same flags are set.
void PlacementMgr::threadFn(sead::Thread* thread, sead::MessageQueue::Element msg) {
    if (sFlags.isOn(MgrStaticFlags::ThreadSuspended)) {
        mRequestedMsg &= ~(1 << msg);
        return;
    }

    mMessage = msg;
    mJobType = 0;

    if (mFlags.isOn(MgrFlag::Paused)) {
        mRequestedMsg &= ~(1 << msg);
        return;
    }

    if (mFlags.isOff(MgrFlag::PhysicsJobsRan)) {
        phys::PhysicsMemSys::instance()->runJobsMaybe("placement_mgr");
        mFlags.set(MgrFlag::PhysicsJobsRan);
    }

    mFlags.set(MgrFlag::ThreadBusy);

    bool did_traverse = false;
    switch (msg) {
    case 1:
        mJobType = 1;
        threadTraverse(mTraverseResultIdx);
        mFlags.set(MgrFlag::RequestMassRendererSetup);
        mFlags.set(MgrFlag::RequestMassRendererUpdate);
        mStateFlags.set(StateFlag::TraverseDone);
        did_traverse = true;
        break;
    case 2:
        threadLoadUnloadCheck(0, 0);
        break;
    case 3:
    case 4: {
        const s32 column = (static_cast<s32>(mCameraPos.x) + 5000) / 1000;
        const s32 row = (static_cast<s32>(mCameraPos.z) + 4000) / 1000;
        mPlacementMapMgr->updateMapArrayPtrsForPosition(column, row);
        mPlacementMapMgr->unloadMapsThatAreTooFar();
        threadLoadUnloadCheck(0, 1);
        mPlacementMapMgr->updateHkscLoadStatusesMaybe();
        threadTraverse(mTraverseResultIdx);

        const s32 old_idx = mTraverseResultIdx;
        mTraverseResultIdx = 1 - old_idx;
        if (msg == 3) {
            mPlacementActors->threadSpawnGenGroupActors(mCameraPos,
                                                        &mTraverseResults[old_idx].actors);
            mLoadState = 4;
            threadLoadUnloadCheck(1, 0);
        }
        mFlags.reset(MgrFlag::LoadingMaps);
        break;
    }
    case 5:
        mPlacementActors->reinitActorDataEntryForTreeBuild();
        mPlacementActors->rebuildTree(mPlacementTree);
        break;
    default:
        break;
    }

    const s32 idx = did_traverse ? mTraverseResultIdx : 1 - mTraverseResultIdx;
    const f32 dx = mPrevPlayerPos.x - mPlayerPos.x;
    const f32 dy = mPrevPlayerPos.y - mPlayerPos.y;
    const f32 dz = mPrevPlayerPos.z - mPlayerPos.z;
    const f32 dist = std::sqrt(dx * dx + dy * dy + dz * dz);

    bool should_check;
    if (mStatus == Status::WaitingForDirectActorGen) {
        should_check = true;
    } else {
        should_check = dist > 2.0f && mStatus == Status::Idle;
        if (mStatus == Status::WaitingForUnload) {
            mFlags.set(MgrFlag::RequestMassRendererSetup);
            mFlags.set(MgrFlag::RequestMassRendererUpdate);
        }
    }

    if (mFlags.isOff(MgrFlag::DynamicMapRenderPending) && mFlags.isOff(MgrFlag::DynamicMapLoaded)) {
        if (!(mNumRegisteredObjects < 1 && !(did_traverse || should_check || mLoadState == 3)))
            threadHandleChecksAndDirectActorGen(idx);
    }

    if (mFlags.isOn(MgrFlag::RequestMassRendererSetup)) {
        mJobType = 2;
        if (mStateFlags.isOff(StateFlag::MassRendererDisabled))
            mMassRenderer->setup(mTraverseResults[idx].pre_actors, mCameraPos, 1000.0f);
        mFlags.reset(MgrFlag::RequestMassRendererSetup);
    }

    if (mFlags.isOn(MgrFlag::RequestMassRendererUpdate)) {
        mJobType = 3;
        if (mStateFlags.isOff(StateFlag::MassRendererDisabled))
            mMassRenderer->update(this);
        mFlags.reset(MgrFlag::RequestMassRendererUpdate);
    }

    if (did_traverse)
        mFlags.set(MgrFlag::DidTraverse);

    if (mFlags.isOn(MgrFlag::DynamicMapLoaded)) {
        mFlags.set(MgrFlag::DynamicMapRenderPending);
        mFlags.reset(MgrFlag::DynamicMapLoaded);
    }

    mRequestedMsg &= ~(1 << msg);
    mMessage = 0;
    mJobType = 0;
    mFlags.reset(MgrFlag::ThreadBusy);
}

// NON_MATCHING: codegen-only differences throughout. This build keeps `this` and the loop
// counters in different callee-saved registers, lays out the stack frame differently (0xb0 vs
// 0x90), schedules the sead string tokenisation and the object loops differently and uses the
// helpers on Object/PlacementTree/PtrArray where the original open-codes the equivalent. The set
// of objects, flags, name lists and messages that are processed, and their order, is identical.
void PlacementMgr::threadTraverse(s32 idx) {
    mFlags.set(MgrFlag::TraverseInProgress);

    // Clear the traverse markers of every actor data entry.
    for (s32 i = 0; i < mPlacementActors->mActorDataMapSize; ++i) {
        auto& data = mPlacementActors->mActorData[i];
        if (idx + 1 < 0x40)
            data.mFlags.resetBit(static_cast<ActorData::Flag>(idx + 1));
        data.mFlags.resetBit(ActorData::Flag::InTraverseArea);
    }

    const u32 mgr_flags = mFlags.getDirect();
    u32 traverse_flags;
    if ((mgr_flags & u32(MgrFlag::KeepPreActors)) == 0) {
        traverse_flags = ((mgr_flags >> 4) & 1) ^ 0xff;
        mTraverseResults[mTraverseResultIdx].pre_actors.clear();
    } else {
        traverse_flags = 0xfe;
    }
    traverse_flags ^= (mgr_flags >> 2) & 2;

    mTraverseResults[mTraverseResultIdx].actors.clear();
    mTraverseResults[mTraverseResultIdx].undispCutOrPreActorXLinkOrChemicalObjects.clear();
    mTraverseResults[mTraverseResultIdx].flag1Objects.clear();
    mTraverseResults[mTraverseResultIdx].canGetPouchObjects.clear();
    mTraverseResults[mTraverseResultIdx].hasCreateOrDeleteLinkObjects.clear();
    mTraverseResults[mTraverseResultIdx].dragon_item_drop_targets.clear();
    mTraverseResults[mTraverseResultIdx].treeOrBushObjects.clear();

    s32 num_points = 0;
    sead::SafeArray<sead::Vector3f, 64> positions;
    sead::SafeArray<f32, 64> distances;
    {
        const auto lock = sead::makeScopedLock(mCS);
        num_points = mNumTraversePoints;
        for (s32 i = 0; i < num_points; ++i) {
            positions[i] = mTraversePointPositions[i];
            distances[i] = mTraversePointDistances[i];
        }
    }

    if (num_points < 1) {
        // No traverse points: spawn around the camera instead.
        sead::Vector3f cull_pos = mCameraPos;
        if (mUseTraverseCullY)
            cull_pos.y = mTraverseCullY;

        sead::Buffer<int>* load_data = nullptr;
        s32 far_field = 0;
        if (mUseFarModelCullMgr) {
            auto* cull = gfx::System::instance()->getFarModelCullMgr();
            load_data = cull->callLoadData(cull_pos);
            far_field = cull->getSortedCount();
        }

        mPlacementTree->checkSpawnStuff(1, &mTraverseResults[mTraverseResultIdx], this,
                                        mCachedTraverseTreeIndex, traverse_flags, &mCameraPos,
                                        load_data, 30.0f, far_field, -1);
    } else {
        const f32 max_distance = mTraversePointMaxDistance;

        // Find the last point that is already within the activation distance.
        s32 start = 0;
        for (s32 i = 0; i < num_points; ++i) {
            if (max_distance <= distances[i])
                break;
            start = i;
        }

        for (s32 i = start; i < num_points; ++i) {
            if (distances[i] < max_distance + 1000.0f) {
                sead::Vector3f pos = positions[i];
                pos.x = sead::Mathf::clamp(pos.x, -4999.0f, 4999.0f);
                pos.z = sead::Mathf::clamp(pos.z, -3999.0f, 3999.0f);

                const s32 tree_index =
                    mPlacementTree->calcIndexFromPosition(pos, mPlacementTree->mBuffer.size() - 1);
                auto* cull = gfx::System::instance()->getFarModelCullMgr();
                auto* load_data = cull->callLoadData(pos);
                mPlacementTree->checkSpawnStuff(1, &mTraverseResults[mTraverseResultIdx], this,
                                                tree_index, traverse_flags, &pos, load_data, 30.0f,
                                                cull->getSortedCount(), i);
            }
        }

        if (static_cast<s32>(mStartTick) == 0) {
            const sead::Vector3f& origin = positions[start];
            const s32 size = mTraverseResults[mTraverseResultIdx].pre_actors.size();
            for (s32 i = 0; i < size; ++i) {
                for (s32 j = i + 1; j < size; ++j) {
                    Object* a = mTraverseResults[mTraverseResultIdx].pre_actors[i];
                    Object* b = mTraverseResults[mTraverseResultIdx].pre_actors[j];
                    const sead::Vector3f& at = a->getTranslate();
                    const sead::Vector3f& bt = b->getTranslate();
                    const f32 a_dist = (at.x - origin.x) * (at.x - origin.x) +
                                       (at.z - origin.z) * (at.z - origin.z);
                    const f32 b_dist = (bt.x - origin.x) * (bt.x - origin.x) +
                                       (bt.z - origin.z) * (bt.z - origin.z);
                    if (b_dist < a_dist)
                        mTraverseResults[mTraverseResultIdx].pre_actors.swap(i, j);
                }
            }
        }
    }

    // mStr1..mStr3 are comma separated unit config name lists read by the placement area manager.
    // The first one selects pre-actors that must be kept in the first 3200 entries.
    {
        sead::FixedSafeString<256> names;
        {
            const auto lock = sead::makeScopedLock(mCS);
            names = mStr3;
        }
        if (!names.isEmpty()) {
            sead::SafeArray<sead::FixedSafeString<64>, 32> tokens;
            const u8 count = parseNameList(tokens, names);
            auto& pre_actors = mTraverseResults[mTraverseResultIdx].pre_actors;
            const s32 size = pre_actors.size();
            if (size > 0xc80 && count != 0) {
                s32 dst = 0xc80;
                for (s32 i = 0xc80; i < size; ++i) {
                    Object* obj = pre_actors[i];
                    for (u8 t = 0; t < count; ++t) {
                        if (sead::SafeString(obj->getUnitConfigName()).findIndex(tokens[t]) == -1)
                            continue;
                        if (dst < size) {
                            --dst;
                            if (dst >= 0 && dst < size)
                                pre_actors.swap(dst, i);
                        }
                    }
                }
            }
        }
    }

    // Register the objects that were marked as registered during the last frame.
    for (s32 i = 0; i < mNumRegisteredObjects; ++i) {
        Object* obj = mRegisteredObjects[i];
        if (mTraverseResults[mTraverseResultIdx].actors.indexOf(obj) == -1)
            mTraverseResults[mTraverseResultIdx].actors.pushBack(obj);
    }

    // Add the dragons and their LOD objects.
    for (int d = 0; d < 3; ++d) {
        Object* dragon = mPlacementActors->mDragons[d];
        if (dragon == nullptr || dragon->getTranslate().y <= 0.0f)
            continue;

        mTraverseResults[mTraverseResultIdx].actors.pushBack(dragon);
        if (Object* lod = dragon->getPlacementLODLinkObj_0())
            mTraverseResults[mTraverseResultIdx].actors.pushBack(lod);
    }

    // The second name list brings the LOD objects linked from pre-actors to the front.
    {
        sead::FixedSafeString<256> names;
        {
            const auto lock = sead::makeScopedLock(mCS);
            names = mStr2;
        }
        if (!names.isEmpty()) {
            sead::SafeArray<sead::FixedSafeString<64>, 32> tokens;
            const u8 count = parseNameList(tokens, names);
            auto& pre_actors = mTraverseResults[mTraverseResultIdx].pre_actors;
            if (pre_actors.size() > 0) {
                if (count != 0) {
                    for (s32 i = 0; i < pre_actors.size(); ++i) {
                        Object* lod = pre_actors[i]->findPlacementLODLinkObject_0(nullptr);
                        if (lod == nullptr)
                            continue;

                        bool matched = false;
                        for (u8 t = 0; t < count; ++t) {
                            if (tokens[t].isEmpty())
                                continue;
                            if (sead::SafeString(lod->getUnitConfigName()).findIndex(tokens[t]) !=
                                -1) {
                                matched = true;
                                break;
                            }
                        }
                        if (!matched)
                            continue;

                        const s32 found = pre_actors.search(lod);
                        if (found == -1) {
                            lod->getFlags0().reset(Object::Flag0::LinkTagResolved);
                            pre_actors.replace(i, lod);
                        } else if (found > i) {
                            pre_actors.swap(i, found);
                        }
                    }
                } else {
                    for (s32 i = 0; i < pre_actors.size(); ++i)
                        pre_actors[i]->findPlacementLODLinkObject_0(nullptr);
                }
            }
        }
    }

    // The third name list marks the matching pre-actors as link tag resolved.
    {
        sead::FixedSafeString<256> names;
        {
            const auto lock = sead::makeScopedLock(mCS);
            names = mStr1;
        }
        if (!names.isEmpty()) {
            sead::SafeArray<sead::FixedSafeString<64>, 32> tokens;
            const u8 count = parseNameList(tokens, names);
            auto& pre_actors = mTraverseResults[mTraverseResultIdx].pre_actors;
            const s32 size = pre_actors.size();
            if (size > 0 && count != 0) {
                for (s32 i = 0; i < size; ++i) {
                    Object* obj = pre_actors[i];
                    for (u8 t = 0; t < count; ++t) {
                        if (sead::SafeString(obj->getUnitConfigName()).findIndex(tokens[t]) != -1) {
                            obj->getFlags0().set(Object::Flag0::LinkTagResolved);
                            break;
                        }
                    }
                }
            }
        }
    }

    const s16 next_id = mNextObjectId;
    ++mNextObjectId;

    // Update the generation groups of the actors.
    {
        auto& actors = mTraverseResults[mTraverseResultIdx].actors;
        for (s32 i = 0; i < actors.size(); ++i) {
            Object* obj = actors[i];
            if (obj->getHardModeFlags().isOff(Object::HardModeFlag::ActorCreated))
                continue;

            if (obj->hasGenGroup()) {
                GenGroup* group = obj->getLinkData()->mGenGroup;
                if (group != nullptr && group->hasNoObjectWithId(&next_id)) {
                    const u32 flag = 0;
                    group->changeHardModeFlag(flag, false);
                }
            } else if (obj->getId() != next_id) {
                obj->getHardModeFlags().reset(Object::HardModeFlag::ActorCreated);
            }
        }
    }

    // Register every pre-actor and update its actor data.
    {
        auto& pre_actors = mTraverseResults[mTraverseResultIdx].pre_actors;
        for (s32 i = 0; i < pre_actors.size(); ++i) {
            Object* obj = pre_actors[i];
            auto& data = mPlacementActors->mActorData[obj->getActorDataIdx()];

            if (data.mFlags.isOnBit(ActorData::Flag::IsGrassCut)) {
                if (obj->getId() != next_id)
                    obj->getFlags0().reset(Object::Flag0::PendingDelete);
                const sead::Vector3f pos = obj->getTranslate();
                if (obj->getFlags0().isOff(Object::Flag0::PendingDelete)) {
                    if (isInWater(pos))
                        obj->getFlags0().set(Object::Flag0::PendingDelete);
                } else {
                    if (!isUnderWater(pos))
                        obj->getFlags0().reset(Object::Flag0::PendingDelete);
                }
            }

            if (obj->getId() != next_id) {
                obj->setFadeCounter(0);
                if (obj->shouldRevive() &&
                    obj->getFlags0().isOff(Object::Flag0::IgnoreStaticCompound)) {
                    if (obj->getFlags0().isOff(Object::Flag0::StaticCompoundInstanceEnabled) &&
                        obj->getStaticCompoundActorId() >= 0) {
                        if (data.mFlags.isOnBit(ActorData::Flag::MapConstActive)) {
                            if (auto* map = mPlacementMapMgr->getMap(obj->getIdx()))
                                map->setStaticCompoundInstanceEnabled(obj, true);
                        }
                    }
                    auto4(obj, true);
                }
            }

            data.mSpawnState = 0;
            data.mModelState = 0xff;
            if (idx + 1 < 0x40)
                data.mFlags.setBit(static_cast<ActorData::Flag>(idx + 1));
            obj->setId(mNextObjectId);
        }
    }

    // Mark the remaining result arrays as seen in this traverse.
    sead::PtrArray<Object>* lists[8] = {
        &mTraverseResults[mTraverseResultIdx].pre_actors,
        &mTraverseResults[mTraverseResultIdx].actors,
        &mTraverseResults[mTraverseResultIdx].undispCutOrPreActorXLinkOrChemicalObjects,
        &mTraverseResults[mTraverseResultIdx].flag1Objects,
        &mTraverseResults[mTraverseResultIdx].canGetPouchObjects,
        &mTraverseResults[mTraverseResultIdx].hasCreateOrDeleteLinkObjects,
        &mTraverseResults[mTraverseResultIdx].dragon_item_drop_targets,
        &mTraverseResults[mTraverseResultIdx].treeOrBushObjects,
    };

    for (s32 arr = 1; arr < 8; ++arr) {
        auto& list = *lists[arr];
        const s32 size = list.size();
        if (size < 1)
            continue;

        const bool mark_actor_data = arr == 3 && idx + 1 < 0x40;
        if (arr == 1) {
            for (s32 i = 0; i < size; ++i) {
                Object* obj = list[i];
                auto& data = mPlacementActors->mActorData[obj->getActorDataIdx()];
                if (data.mFlags.isOffBit(ActorData::Flag::IsGrassCut)) {
                    obj->setId(mNextObjectId);
                    continue;
                }

                if (obj->getId() != next_id)
                    obj->getFlags0().reset(Object::Flag0::PendingDelete);
                const sead::Vector3f pos = obj->getTranslate();
                if (obj->getFlags0().isOff(Object::Flag0::PendingDelete)) {
                    if (isInWater(pos))
                        obj->getFlags0().set(Object::Flag0::PendingDelete);
                } else {
                    if (!isUnderWater(pos))
                        obj->getFlags0().reset(Object::Flag0::PendingDelete);
                }

                obj->setId(mNextObjectId);
                if (mark_actor_data)
                    data.mFlags.setBit(static_cast<ActorData::Flag>(idx + 1));
            }
        } else {
            for (s32 i = 0; i < size; ++i) {
                Object* obj = list[i];
                obj->setId(mNextObjectId);
                if (mark_actor_data)
                    mPlacementActors->mActorData[obj->getActorDataIdx()].mFlags.setBit(
                        static_cast<ActorData::Flag>(idx + 1));
            }
        }
    }

    eco::Ecosystem::instance()->getLevelSensor()->calculatePoints();
    mTraversePointsValid = 0;
    mFlags.reset(MgrFlag::TraverseInProgress);

    if (mStatus == Status::WaitingForFirstTraverse) {
        mStatus = Status::WaitingForSecondTraverse;
    } else if (mStatus == Status::WaitingForSecondTraverse) {
        mStatus = Status::WaitingForUnload;
    }

    if (mLoadState == 2)
        mLoadState = 3;
}

bool PlacementMgr::invoked1(Task* task) {
    if (!sead::IsDerivedFrom<act::BaseProcCreateTask>(task))
        return false;

    auto* create_task = static_cast<act::BaseProcCreateTask*>(task);
    Object* obj = create_task->getMapObject();
    if (obj == nullptr)
        return false;

    if (obj->getId() == mNextObjectId)
        return false;

    ObjectLinkData* link_data = obj->getLinkData();
    if (link_data != nullptr) {
        if (!link_data->isGenGroupReadyToSpawn())
            return false;
    }

    return true;
}

bool PlacementMgr::invoked2(void* arg) {
    invoked2_(arg);
    return true;
}

// NON_MATCHING: the state machine is identical, but this build lays out the shared "return
// false" block and the case-2 branch with the opposite polarity, which shifts a few branch
// targets (the code size is the same).
bool PlacementMgr::calcRemoveInnerData() {
    switch (mRemovalState) {
    case 0:
        for (s32 i = 0; i < mNumRegisteredObjects; ++i)
            mRegisteredObjects[i]->resetFlags0(Object::Flag0::IsRegistered);
        mNumRegisteredObjects = 0;

        mPlacementMapMgr->routeStuff(mTeraSystem);

        delete mVillagerMgr;
        mVillagerMgr = nullptr;

        delete mPlacementObjs;

        for (auto& r : mTraverseResults)
            r.pre_actors.freeBuffer();
        for (auto& r : mTraverseResults)
            r.actors.freeBuffer();
        for (auto& r : mTraverseResults)
            r.undispCutOrPreActorXLinkOrChemicalObjects.freeBuffer();
        for (auto& r : mTraverseResults)
            r.flag1Objects.freeBuffer();
        for (auto& r : mTraverseResults)
            r.canGetPouchObjects.freeBuffer();
        for (auto& r : mTraverseResults)
            r.hasCreateOrDeleteLinkObjects.freeBuffer();
        for (auto& r : mTraverseResults)
            r.dragon_item_drop_targets.freeBuffer();
        for (auto& r : mTraverseResults)
            r.treeOrBushObjects.freeBuffer();

        if (mClusteredRenderer != nullptr) {
            mClusteredRenderer->destroy();
            mClusteredRenderer = nullptr;
        }

        delete mPlacementTree;
        mPlacementTree = nullptr;

        mMassRenderer->beginRelease();

        mRemovalState++;
        return false;
    case 1:
        if (!mMassRenderer->releaseNextSlot())
            return false;

        delete mMassRenderer;
        mMassRenderer = nullptr;

        if (mFlags.isOff(MgrFlag::DestroyManagers)) {
            mPlacementMapMgr->removeInnerData();
            mPlacementActors->removeInnerData1();
        }

        mRemovalState++;
        return false;
    case 2:
        if (mFlags.isOn(MgrFlag::DestroyManagers)) {
            mRemovalState = 3;
            return false;
        }

        if (mPlacementActors->removeInnerData2())
            mRemovalState++;
        return false;
    case 3:
        delete mPlacementNavi;
        mPlacementNavi = nullptr;
        if (mDebugHeapMarker != nullptr)
            operator delete(mDebugHeapMarker);

        if (mFlags.isOff(MgrFlag::DestroyManagers)) {
            removeUnusedStaticActors();
            for (s32 i = 0; i < 0x40; ++i)
                mPlacementMapMgr->mMaps[i + mPlacementMapMgr->mNumMaps].unloadStaticMubin();
            mPlacementActors->setNumInUseForStaticGroup(mNumStaticObjs);
        } else {
            delete mPlacementMapMgr;
            delete mPlacementActors;
            delete mPlacement18;
            mPlacementActors = nullptr;
            mPlacementMapMgr = nullptr;
            mPlacement18 = nullptr;
        }

        mRemovalState++;
        return true;
    default:
        return true;
    }
}

void PlacementMgr::initBeforeStageGenB() {
    mPlacementMapMgr->updateHkscLoadStatusesMaybe();

    mMassRenderer->setup(mTraverseResults[1 - mTraverseResultIdx].pre_actors, mCameraPos, 1000.0f);
    mMassRenderer->update(this);
}

void PlacementMgr::stopThreads() {
    if (mThread != nullptr) {
        mFlags.set(MgrFlag::Paused);
        mCounter = 0;
    }

    stopThread();
}

void PlacementMgr::stopThread() {
    if (mThread != nullptr) {
        mThread->quitAndDestroySingleThread(false);
        phys::PhysicsMemSys::instance()->destroyThread(mThread, false);
        delete mThread;
        mThread = nullptr;
    }

    if (mClusteredRenderer != nullptr)
        mClusteredRenderer->stopThread();
}

void PlacementMgr::createMapsAndInitAndStartPlacementThread(
    sead::Heap* heap, gsys::ModelScene* scene, act::ActorCreator* actor_creator,
    MapProperties* map_props, const sead::Vector3f* pos, sead::Heap* debug_heap, s32 num_objs) {
    mFlags.set(MgrFlag::DestroyManagers);

    mPlacementActors = new (heap) PlacementActors(heap, actor_creator, num_objs, debug_heap);

    mPlacement18 = new (heap) Placement18(heap, debug_heap);
    mPlacementActors->mP18 = mPlacement18;

    mPlacementMapMgr = new (heap) PlacementMapMgr(heap, map_props, mPlacementActors, mPlacement18);

    if (sSomeStageGlobal != nullptr) {
        nullsub_3745(sSomeStageGlobal, map_props);
    }

    sPlacementMapMgr = mPlacementMapMgr;
    mPlacementMapMgr->initStaticMaps(heap);

    initAndStartPlacementThread(mPlacementActors, mPlacementMapMgr, mPlacement18, heap, scene,
                                actor_creator, map_props, pos, debug_heap);
}

}  // namespace ksys::map
