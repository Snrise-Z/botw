#include "Game/Scene/ResidentActorMgr.h"

#include <heap/seadExpHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/GameConfig.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(ResidentActorMgr)

// NON_MATCHING: the member initialisation order and register allocation differ; the code is
// otherwise identical. The constructor is kept out of line because createInstance calls it.
__attribute__((noinline)) ResidentActorMgr::ResidentActorMgr() {
    mResidentActors.setBuffer(40, mResidentActorBuffer);
    mResidentActorHandlePool.init();
    mOnlyResHandlePool.init();
}

void ResidentActorMgr::init(sead::Heap* heap) {
    mHeap = sead::ExpHeap::create(0xa00000, "MemoryResidentActor", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, true);
    ksys::act::ActorHeapUtil::instance()->setMemoryResidentActorHeap(mHeap);
}

void ResidentActorMgr::loadByml() {
    ksys::res::LoadRequest request;
    request.mRequester = "ResidentActorMgr";
    request.mIsOnDemandLoad = true;
    request.mLoadCompressed = false;
    mRes.requestLoad("Actor/ResidentActors.byml", &request, nullptr);
}

bool ResidentActorMgr::resIsReady() const {
    return mRes.isReadyOrNeedsParse();
}

bool ResidentActorMgr::parseResource() {
    return mRes.parseResource(nullptr);
}

// NON_MATCHING: identical control flow, calls and constants; only register allocation and the
// stack frame layout differ.
void ResidentActorMgr::generateResidentActors(sead::Heap* res_heap) {
    auto* res = sead::DynamicCast<sead::DirectResource>(mRes.getResource());
    al::ByamlIter iter(res->getRawData());
    const s32 num = iter.getSize();
    if (num < 1)
        return;

    for (s32 i = 0; i != num; ++i) {
        al::ByamlIter actor_iter;
        al::ByamlIter scale_iter;
        if (!iter.tryGetIterByIndex(&actor_iter, i))
            continue;

        const char* name = "";
        actor_iter.tryGetStringByKey(&name, "name");

        bool only_res = false;
        actor_iter.tryGetBoolByKey(&only_res, "only_res");

        ksys::act::InstParamPack params;

        sead::Vector3f scale;
        if (actor_iter.tryGetIterByKey(&scale_iter, "scale") &&
            scale_iter.tryGetFloatByKey(&scale.x, "x") &&
            scale_iter.tryGetFloatByKey(&scale.y, "y") &&
            scale_iter.tryGetFloatByKey(&scale.z, "z")) {
            params->addScale(scale);
        }

        sead::Heap* heap;
        ksys::act::BaseProcHandle* handle;
        if (only_res) {
            heap = res_heap;
            handle = mOnlyResHandlePool.alloc();
        } else {
            heap = mHeap;
            handle = mResidentActorHandlePool.alloc();
            params->addSystemBits();
        }

        params->addPosition(sead::Vector3f(-1060.0f, 250.0f, 1830.0f));

        if (sead::SafeString("GameROMPlayer") == name) {
            params->addMA(4);
        } else if (sead::SafeString("WakeBoardRope") == name) {
            params->addScale(sead::Vector3f(1.0f, 3.0f, 1.0f));
            params->addModelUser("WakeBoardPlayer");
        }

        ksys::act::ActorCreator::instance()->requestCreateActor(name, heap, handle, &params,
                                                                nullptr, 1);
    }
}

// NON_MATCHING: identical control flow and calls; only register allocation differs.
void ResidentActorMgr::finishLoadingResidentActors() {
    if (ksys::GameConfig::getInstance()->mIsBootupPatrol)
        ksys::act::BaseProcMgr::instance()->writeResidentActorsCsv(
            "%PROJECT_ROOT%/Log/BootupPatrol/resident_actors.csv");

    if (mOnlyResHandlePool.mHandles.size() != 0) {
        for (auto& handle : mOnlyResHandlePool.mHandles)
            handle.deleteProc();

        for (s32 i = 0; i < mOnlyResHandlePool.mHandles.size(); ++i) {
            auto* handle = mOnlyResHandlePool.mHandles(i);
            handle->deleteProc();
            mOnlyResHandlePool.free(handle);
        }
    }
    mOnlyResHandlePool.mHandles.clear();

    if (mResidentActorHandlePool.mHandles.size() != 0) {
        for (auto& handle : mResidentActorHandlePool.mHandles) {
            auto* proc = handle.getProc();
            if (sead::DynamicCast<ksys::act::Actor>(proc)) {
                handle.releaseProc();
                if (!mResidentActors.isFull())
                    mResidentActors.pushBack(proc);
            }
        }
    }

    if (auto* player = uking::act::PlayerInfo::instance()->getPlayer())
        static_cast<uking::act::Player*>(player)->initResidentActors();
}

bool ResidentActorMgr::allActorsLoaded() const {
    const s32 num_only_res = mOnlyResHandlePool.mHandles.size();
    for (s32 i = 0; i < num_only_res; ++i) {
        if (!mOnlyResHandlePool.mHandles[i]->isProcReady())
            return false;
    }

    const s32 num_resident = mResidentActorHandlePool.mHandles.size();
    for (s32 i = 0; i < num_resident; ++i) {
        if (!mResidentActorHandlePool.mHandles[i]->isProcReady())
            return false;
    }

    return true;
}

void ResidentActorMgr::sleepResidentActors() {
    for (auto& proc : mResidentActors)
        proc.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

// NON_MATCHING: identical code; only register allocation differs.
void ResidentActorMgr::wakeUpGameROMPlayer() {
    for (auto& proc : mResidentActors) {
        if (!proc.getName().isEmpty() && sead::SafeString("GameROMPlayer") == proc.getName())
            proc.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
}

bool ResidentActorMgr::hasLoadedResidentActors() const {
    return mResidentActors.size() != 0;
}

// NON_MATCHING: identical control flow; only register allocation differs.
ksys::act::BaseProc* ResidentActorMgr::getActorByName(const sead::SafeString& name) const {
    for (auto& proc : mResidentActors) {
        if (name == proc.getName())
            return &proc;
    }
    return nullptr;
}

}  // namespace uking
