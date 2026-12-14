#include "KingSystem/ActorSystem/actActorCreator.h"
#include <heap/seadExpHeap.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcCreateTask.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLinkTag.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys::act {

/// Hash ID used when there is no mubin iterator and therefore no HashId to read.
static constexpr u32 cNoHashId = 0;

SEAD_SINGLETON_DISPOSER_IMPL(ActorCreator)

ActorCreator::ActorCreator() {
    mActorList.initOffset(Actor::getCreatorListNodeOffset());
    mActorFactory = nullptr;
    mEnableDistanceChecks = false;
    mBlockSpawns = false;
    mEnableActorLookupFailureLog = true;
    mForBaseProcDualHeap = nullptr;
    mPlacementMgrHeap = nullptr;
}

void ActorCreator::onTaskRemoved(const TaskRemoveCallbackContext& context) {
    if (!context.mTask)
        return;

    auto* task = sead::DynamicCast<BaseProcCreateTask>(context.mTask);
    if (task)
        task->onBaseProcCreationFailed(nullptr, true);
}

ActorCreator::~ActorCreator() = default;

// NON_MATCHING: codegen only. Register allocation and instruction scheduling differ: the placement
// scale is spilled to the stack instead of being kept live across the inlined placement map lookup,
// and that lookup (as well as the inlined matrix rotation) is scheduled in a different order.
BaseProc* ActorCreator::doCreateProc(BaseProcCreateArg& arg) {
    BaseProc* proc = mActorFactory->createActor(arg);
    if (!proc) {
        ActorSystem::instance()->handleActorCreateFailure();
        if (arg.map_object)
            arg.map_object->onBaseProcCreated(nullptr);
        return nullptr;
    }

    u32 hash_id = 0;
    if (arg.mubin_iter)
        arg.mubin_iter->tryGetParamUIntByKey(&hash_id, "HashId");

    // Link tags are placement objects that are not Actors, so they only need their placement
    // information to be set up.
    if (auto* link_tag = sead::DynamicCast<map::LinkTag>(proc)) {
        link_tag->mObject = arg.map_object;
        if (arg.mubin_iter) {
            link_tag->mIter = *arg.mubin_iter;
            link_tag->mHashId = hash_id;
        }

        if (!proc->getBaseProcLinkData())
            proc->deleteLater(BaseProc::DeleteReason::CreateFailed);
        return proc;
    }

    auto* actor = sead::DynamicCast<Actor>(proc);
    actor->mMapObject = arg.map_object;
    actor->mCreateArgBaseProcLink = arg.proc_link;
    if (!proc->getBaseProcLinkData()) {
        proc->deleteLater(BaseProc::DeleteReason::CreateFailed);
        return proc;
    }

    const f32 info_scale = InfoData::instance()->getScale(arg.proc_name.cstr());

    sead::Vector3f scale;
    if (!arg.mubin_iter) {
        scale.set(info_scale, info_scale, info_scale);
        phys::StaticCompoundRigidBodyGroup* field_body_group = nullptr;
        actor->setMtxAndScale(cNoHashId, sead::Matrix34f::ident, scale, field_body_group);
    } else {
        sead::Matrix34f mtx;
        if (arg.map_object) {
            mtx.makeRT(arg.map_object->getRotate(), arg.map_object->getTranslate());
            scale = arg.map_object->getScale();
        } else {
            map::SRT srt{sead::Vector3f::ones, sead::Vector3f::zero, sead::Vector3f::zero};
            arg.mubin_iter->getSRT(&srt);
            mtx.makeRT(srt.rotate, srt.translate);
            scale = srt.scale;
        }

        phys::StaticCompoundRigidBodyGroup* field_body_group = getFieldBodyGroup(arg.map_object);
        actor->setMtxAndScale(hash_id, mtx, scale * info_scale, field_body_group);
        actor->mMapObjIter = *arg.mubin_iter;
    }

    ActorInitArg init_arg{arg.params, ActorInitArg::cDefaultFlags, sead::SafeString("")};
    if (init_arg.params) {
        parseActorParams(actor->getMapObjIter(), actor, init_arg.params, &init_arg.name,
                         &init_arg.flags, info_scale);
    } else if (!arg.mubin_iter) {
        actor->mScale = sead::Vector3f(info_scale, info_scale, info_scale);
    }

    const bool ok = actor->postCreateInit(init_arg, arg.heap, -1);

    // The dual heap must be an ExpHeap; the cast is only used to check the runtime type.
    sead::DynamicCast<sead::ExpHeap>(actor->mDualHeap);
    if (!ok) {
        actor->deleteLater(BaseProc::DeleteReason::CreateFailed);
        return proc;
    }

    arg.heap2 = actor->mDualHeap2 ? actor->mDualHeap2 : actor->mDualHeap;
    {
        const auto lock = sead::makeScopedLock(mActorListCS);
        mActorList.pushBack(actor);
    }
    actor->mCreator = this;
    return actor;
}

bool ActorCreator::requestCreateMapActor(const char* name, sead::Heap* heap,
                                         map::MubinIter* mubin_iter, map::Object* map_object,
                                         BaseProcHandle* handle, int task_lane_id,
                                         InstParamPack* params) {
    const char* actor_profile;
    if (!InfoData::instance()->getActorProfile(&actor_profile, name))
        return false;

    const char* actor_class;
    ActorTemplate::instance()->getActorClass(&actor_class, actor_profile);

    return requestCreateActor_(actor_class, name, heap, mubin_iter, map_object, handle,
                               task_lane_id, params);
}

BaseProc* ActorCreator::createActor_(const char* actor_class, const char* name, sead::Heap* heap,
                                     InstParamPack* params, bool sleep_after_init, bool) {
    auto* debug_heap = util::getDebugHeap();
    bool has_debug_heap = false;
    if (debug_heap && (debug_heap == heap || debug_heap->isInclude(heap))) {
        res::ResourceMgrTask::instance()->controlField9c0d88(false);
        has_debug_heap = true;
    }

    const bool is_high_priority_thread = BaseProcMgr::instance()->isHighPriorityThread();
    SEAD_ASSERT(is_high_priority_thread);

    BaseProcCreateTaskData data;
    data.mHeap = heap;
    data.mProcClass = actor_class;
    data.mProcName = name;
    data.mCreateDelegate = &mCreateProcDelegate;
    data.mSleepAfterInit = sleep_after_init;
    if (params) {
        data.mParams = &params->getBuffer();
        data.mOtherProc = params->getProc();
    }

    BaseProcCreateRequest req;
    req.task_remove_callback = nullptr;
    req.task_lane_id = static_cast<u32>(BaseProcCreateTask::LaneId::Lane1);
    req.task_data = &data;
    auto* actor = BaseProcMgr::instance()->createProc(req);
    if (has_debug_heap)
        res::ResourceMgrTask::instance()->controlField9c0d88(true);
    return actor;
}

Actor* ActorCreator::createActor(const char* name, sead::Heap* heap, InstParamPack* params,
                                 bool sleep_after_init, bool block_other_synchronous_spawns) {
    BaseProc* proc = nullptr;
    if (block_other_synchronous_spawns)
        mBlockSpawns = true;

    if (block_other_synchronous_spawns || !mBlockSpawns) {
        const char* profile;
        if (InfoData::instance()->getActorProfile(&profile, name)) {
            const char* actor_class;
            ActorTemplate::instance()->getActorClass(&actor_class, profile);
            proc = createActor_(actor_class, name, heap, params, sleep_after_init);
        }
    }

    auto* actor = sead::DynamicCast<Actor>(proc);
    if (!actor && proc)
        proc->deleteLater(BaseProc::DeleteReason::Normal);

    return actor;
}

bool ActorCreator::requestCreateActor_(const char* actor_class, const char* name, sead::Heap* heap,
                                       map::MubinIter* mubin_iter, map::Object* map_object,
                                       BaseProcHandle* handle, int task_lane_id,
                                       InstParamPack* params) {
    BaseProcCreateTaskData data;
    data.mHeap = heap;
    data.mProcClass = actor_class;
    data.mProcName = name;
    data.mMubinIter = mubin_iter;
    data.mMapObject = map_object;
    data.mCreateDelegate = &mCreateProcDelegate;
    data.mProcHandle = handle;
    if (params) {
        data.mParams = &params->getBuffer();
        data.mOtherProc = params->getProc();
    }

    BaseProcCreateRequest req;
    req.task_lane_id = task_lane_id;
    req.task_data = &data;
    req.task_remove_callback = &mTaskRemovedDelegate;
    return BaseProcMgr::instance()->requestCreateProc(req);
}

bool ActorCreator::requestCreateActor_(const char* actor_class, const char* name, sead::Heap* heap,
                                       map::Object* map_object, BaseProcHandle* handle,
                                       int task_lane_id, InstParamPack* params) {
    BaseProcCreateTaskData data;
    data.mHeap = heap;
    data.mProcClass = actor_class;
    data.mProcName = name;
    data.mCreateDelegate = &mCreateProcDelegate;
    data.mMapObject = map_object;
    data.mProcHandle = handle;
    if (params) {
        data.mParams = &params->getBuffer();
        data.mOtherProc = params->getProc();
    }

    BaseProcCreateRequest req;
    req.task_lane_id = task_lane_id;
    req.task_data = &data;
    req.task_remove_callback = &mTaskRemovedDelegate;
    return BaseProcMgr::instance()->requestCreateProc(req);
}

bool ActorCreator::requestCreateActor(const char* name, sead::Heap* heap, BaseProcHandle* handle,
                                      InstParamPack* params, map::Object* map_object,
                                      int task_lane_id) {
    const char* actor_profile;
    if (!InfoData::instance()->getActorProfile(&actor_profile, name))
        return false;

    const char* actor_class;
    ActorTemplate::instance()->getActorClass(&actor_class, actor_profile);

    if (mBlockSpawns)
        return false;

    return requestCreateActor_(actor_class, name, heap, map_object, handle, task_lane_id, params);
}

phys::StaticCompoundRigidBodyGroup* ActorCreator::getFieldBodyGroup(map::Object* object) {
    if (!object)
        return nullptr;

    const map::MubinIter& iter = object->getMubinIter();
    if (!iter.isValid())
        return nullptr;

    s32 field_body_group_idx = -1;
    iter.tryGetParamIntByKey(&field_body_group_idx, "FieldBodyGroup");
    ++field_body_group_idx;

    const s32 idx = object->getIdx();
    map::PlacementMap& map = map::PlacementMgr::instance()->mPlacementMapMgr->getMap(idx);
    if (map.mMapKind != 1 && field_body_group_idx < 1)
        return nullptr;

    return map.getFieldBodyGroup(field_body_group_idx);
}

// NON_MATCHING: OffsetList iteration
void ActorCreator::enableDistanceUnloadChecks() {
    const auto lock = sead::makeScopedLock(mActorListCS);
    for (auto it = mActorList.robustBegin(); it != mActorList.robustEnd(); ++it) {
        auto& actor = *it;
        if (!isWeaponOrArmor(&actor) || actor.getProfile().include("ArmorExtra"))
            actor.getActorFlags2().set(Actor::ActorFlag2::NoDistanceCheck);
    }
    mEnableDistanceChecks = true;
}

void ActorCreator::eraseActor(Actor* actor) {
    const auto lock = sead::makeScopedLock(mActorListCS);
    mActorList.erase(actor);
    actor->mCreator = nullptr;
}

void ActorCreator::addScale(InstParamPack& pack, float scale) {
    addScale(pack, {scale, scale, scale});
}

void ActorCreator::addScale(InstParamPack& pack, const sead::Vector3f& scale) {
    sead::SafeString key = "@S";
    pack.getBuffer().add(scale, key);
}

bool ActorCreator::isAITreeParam(const InstParamPack::Entry& entry) {
    return sead::SafeString("=AT") == entry.key;
}

void ActorCreator::addAITreeParam(InstParamPack& pack, const sead::SafeString& value,
                                  const sead::SafeString& name) {
    pack.getBuffer().add(true, "=AT");
    pack.getBuffer().add(value, name);
}

void ActorCreator::addAITreeParam(InstParamPack& pack, int value, const sead::SafeString& name) {
    pack.getBuffer().add(true, "=AT");
    pack.getBuffer().add(value, name);
}

void ActorCreator::addAITreeParam(InstParamPack& pack, u32 value, const sead::SafeString& name) {
    pack.getBuffer().add(true, "=AT");
    pack.getBuffer().add(value, name);
}

void ActorCreator::addAITreeParam(InstParamPack& pack, bool value, const sead::SafeString& name) {
    pack.getBuffer().add(true, "=AT");
    pack.getBuffer().add(value, name);
}

void ActorCreator::setCreatePriorityState1(InstParamPack& pack, BaseProc* proc) {
    pack.setProc(proc);
    proc->setCreatePriorityState1();
}

void ActorCreator::setCreatePriorityState2(InstParamPack& pack, BaseProc* proc) {
    pack.setProc(proc);
    proc->setCreatePriorityState2();
    pack->addWait();
}

}  // namespace ksys::act
