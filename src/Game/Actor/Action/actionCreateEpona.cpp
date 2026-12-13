#include "Game/Actor/Action/actionCreateEpona.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Amiibo/amiiboHistory.h"
#include "Game/Amiibo/amiiboMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequest.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

namespace {

/// AmiiboMgr's layout has not been decompiled yet, so the history and position are accessed at
/// their fixed offsets.
AmiiboHistory& getAmiiboHistory(AmiiboMgr* mgr) {
    return *reinterpret_cast<AmiiboHistory*>(reinterpret_cast<u8*>(mgr) + 0x160);
}

sead::Vector3f& getAmiiboPosition(AmiiboMgr* mgr) {
    return *reinterpret_cast<sead::Vector3f*>(reinterpret_cast<u8*>(mgr) + 0x9c);
}

}  // namespace

CreateEpona::CreateEpona(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CreateEpona::~CreateEpona() {
    if (mHandle.isAllocatedOrFailed())
        mHandle.deleteProc();

    if (mQuery)
        ksys::phys::HavokAI::instance()->destroyQuery(mQuery);
}

bool CreateEpona::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: clang elides the intermediate vtable store of NavMeshQueryRequest's base class
// and schedules the remaining stores differently; the constructed object is identical.
void CreateEpona::enter_(ksys::act::ai::InlineParamPack* params) {
    mHistory = getAmiiboHistory(AmiiboMgr::instance());

    if (mHistory.getName().isEmpty())
        return setFailed();

    bool player_stole2 = false;
    if (ksys::gdt::Manager::instance()->getParam().get().getBool(&player_stole2,
                                                                 "IsGet_PlayerStole2") &&
        !player_stole2)
        return setFailed();

    bool in_castle_area = false;
    if (ksys::gdt::Manager::instance()->getParam().get().getBool(&in_castle_area,
                                                                 "IsInHyruleCastleArea") &&
        in_castle_area)
        return setFailed();

    if (AmiiboMgr::instance()->queryHistoryTodayWithWorldMgrCheck(&mHistory, false) &&
        !AmiiboMgr::instance()->guaranteedEpona())
        return setFailed();

    auto* horse_mgr = uking::act::HorseMgr::instance();
    if (horse_mgr == nullptr || horse_mgr->isAmiiboUsed(mHistory.getName())) {
        if (sead::GlobalRandom::instance()->getF32() >= *mCreateStartRate_s &&
            !AmiiboMgr::instance()->guaranteedEpona())
            return setFailed();
    }

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        const u32 climate =
            static_cast<u32>(world_mgr->getClimate(getAmiiboPosition(AmiiboMgr::instance())));
        if (climate <= 0x13 && ((1u << climate) & 0xa60e0u) != 0)
            return setFailed();
    }

    if (horse_mgr != nullptr && !horse_mgr->isUnregisteredHorseAmiibo(mHistory.getName()))
        return setFailed();

    if (mQuery)
        return;

    auto* heap = ksys::phys::HavokAI::instance()->getQueryRequestPool()->getHeap();
    auto* buffer = static_cast<ksys::phys::NavMeshQueryRequest*>(
        heap->alloc(sizeof(ksys::phys::NavMeshQueryRequest), 8));
    if (!buffer) {
        mQuery = nullptr;
        return setFailed();
    }

    mQuery = new (buffer) ksys::phys::NavMeshQueryRequest();
    mQuery->mPosition = getAmiiboPosition(AmiiboMgr::instance());
    mQuery->mRadius = *mAreaSearchRadius_s;
    mQuery->mCharacterRadius = static_cast<f32>(*mAreaSearchCharacterRadius_s);
    mQuery->mFlag = 0;
    mQuery->mSpeed = 2.0f;
    mQuery->mKind = 1;
    mQuery->mMaxDistance = *mAreaThreshold_s;
    ksys::phys::HavokAI::instance()->submitQuery(mQuery);
}

void CreateEpona::leave_() {
    if (mHandle.isAllocatedOrFailed())
        mHandle.deleteProc();

    if (mQuery)
        ksys::phys::HavokAI::instance()->destroyQuery(mQuery);
}

void CreateEpona::loadParams_() {
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mCreateStartRate_s, "CreateStartRate");
}

// NON_MATCHING: clang rematerialises the vertical component of the ray start/end instead of
// keeping it in a callee-saved register, and assigns stack slots differently; the values are
// identical.
void CreateEpona::calc_() {
    if (mHandle.isAllocatedOrFailed()) {
        if (mHandle.isProcReady()) {
            auto* proc = mHandle.getProc();
            if (sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
                if (auto* horse_mgr = uking::act::HorseMgr::instance())
                    horse_mgr->registerAmiiboMaybe(static_cast<ksys::act::Actor*>(proc),
                                                   mHistory.getName());
                mHandle.releaseAndWakeProc();
                AmiiboMgr::instance()->registerAmiibo(&mHistory);
                setFinished();
                return;
            }
            mHandle.deleteProc();
            setFailed();
            return;
        }

        if (mHandle.hasProcCreationFailed()) {
            mHandle.deleteProcIfFailed();
            setFailed();
        }
        return;
    }

    if (!mQuery)
        return;
    if (mQuery->mState != 2)
        return;

    if (mQuery->mDistance >= mQuery->mMaxDistance) {
        sead::Vector3f pos = mQuery->mResultPosition;

        {
            sead::Vector3f start = pos;
            start.y += 2.0f;
            sead::Vector3f end = pos;
            end.y -= 2.0f;

            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
            query.enableLayer(ksys::phys::ContactLayer::EntityGround);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
            query.setStart(start);
            query.setEnd(end);
            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
                query.getHitPosition(&pos);
        }

        uking::act::ActorInstParams inst_params;
        inst_params->addPosition(pos);
        auto* heap = ksys::act::BaseProcHeapMgr::instance()->getHeap();
        ksys::act::ActorCreator::instance()->requestCreateActor("GameRomHorseEpona", heap, &mHandle,
                                                                &inst_params, nullptr, 2);
    } else {
        setFailed();
    }

    ksys::phys::HavokAI::instance()->destroyQuery(mQuery);
    mQuery = nullptr;
}

}  // namespace uking::action
