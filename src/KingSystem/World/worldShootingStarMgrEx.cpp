#include "KingSystem/World/worldShootingStarMgrEx.h"
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

static const sead::SafeString sMainField("MainField");

ShootingStarMgrEx::ShootingStarMgrEx() : mFieldName(sMainField) {}

ShootingStarMgrEx::~ShootingStarMgrEx() {
    mStars.freeBuffer();
}

void ShootingStarMgrEx::init_(sead::Heap* heap) {
    ShootingStarMgr::init_(heap);
    if (!mStars.tryAllocBuffer(0x20, heap))
        return;
}

void ShootingStarMgrEx::calc_() {
    ShootingStarMgr::calc_();

    for (size_t i = 0; i < size_t(mStars.size()); ++i)
        calcShootingStarDLC(mStars[s32(i)]);
}

void ShootingStarMgrEx::spawnStar() {
    ShootingStarMgr::spawnStar();

    mStars.clear();
    setupStars();

    for (size_t i = 0; i < size_t(mStars.size()); ++i)
        mStars[s32(i)]->spawn();
}

void ShootingStarMgrEx::drawDebug2() {}

void calcShootingStarDLC(ShootingStar* star) {
    const sead::SafeString* field_name = &sMainField;
    if (Manager* manager = Manager::instance()) {
        if (auto* mgr = sead::DynamicCast<ShootingStarMgrEx>(manager->getShootingStarMgr()))
            field_name = &mgr->mFieldName;
    }

    if (StageInfo::getCurrentMapType() != *field_name)
        return;

    gdt::Manager* gdt_manager = gdt::Manager::instance();
    if (!gdt_manager) {
        star->mIsQuestFlagSet = false;
        return;
    }

    {
        bool quest_flag_set = false;
        gdt_manager->getParam().get().getBool(&quest_flag_set, star->mQuestFlagName);
        star->mIsQuestFlagSet = quest_flag_set;
        if (!quest_flag_set)
            return;
    }

    if (checkCanFall(star)) {
        Timer::update(&star->mFallTimer, VFR::instance()->getRawDeltaTime());
        if (star->mFallTimer < star->mFallDelay)
            return;

        sead::Vector3f start;
        act::InstParamPack pack;
        setupInstParamPack(star, &pack, &start);

        phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
        query.enableLayer(phys::ContactLayer::EntityGround);
        query.enableLayer(phys::ContactLayer::EntityGroundObject);
        query.enableLayer(phys::ContactLayer::EntityGroundRough);
        query.enableLayer(phys::ContactLayer::EntityGroundSmooth);
        query.enableLayer(phys::ContactLayer::EntityHitOnlyGround);
        query.setStartAndEnd(start, star->mTranslate);
        query.setNormalCheckingMode(phys::RayCast::NormalCheckingMode::FrontFace);

        if (query.worldRayCast(phys::ContactLayerType::Entity)) {
            sead::Vector3f hit_pos;
            query.getHitPosition(&hit_pos);
            if ((hit_pos - star->mTranslate).squaredLength() > 400.0f) {
                star->mFailedRaycastCount =
                    star->mFailedRaycastCount > 59 ? 0 : star->mFailedRaycastCount + 1;
                return;
            }
        }

        if (!star->mHasSpawnedActor) {
            act::ActorCreator::instance()->requestCreateActor(
                "FldObj_DLC_ShootingStarCollaboration", act::BaseProcHeapMgr::instance()->getHeap(),
                nullptr, &pack, nullptr, 1);
            star->mHasSpawnedActor = true;
        }
    } else if (checkCanAppear(star)) {
        act::InstParamPack pack;
        setupInstParamPack(star, &pack, nullptr);

        if (!star->mHasSpawnedActor) {
            act::ActorCreator::instance()->requestCreateActor(
                "FldObj_DLC_ShootingStarCollaboration", act::BaseProcHeapMgr::instance()->getHeap(),
                nullptr, &pack, nullptr, 1);
            star->mHasSpawnedActor = true;
        }
    } else {
        if (star->mCooldownTimer < 10.0f)
            Timer::update(&star->mCooldownTimer, VFR::instance()->getRawDeltaTime());
        else
            star->mCooldownTimer = 10.0f;

        star->mFailedRaycastCount = 0;
        star->mFallTimer = 0.0f;
        star->mFallDelay = 0.5f + sead::GlobalRandom::instance()->getF32();
    }

    ++star->mCalcCount;
}

}  // namespace ksys::world
