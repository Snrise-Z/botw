#include "KingSystem/ActorSystem/actVillagerMgr.h"

#include <basis/seadNew.h>
#include <new>
#include <prim/seadScopedLock.h>
#include <thread/seadThread.h>
#include <thread/seadThreadUtil.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/System/GameConfig.h"

namespace {

/// An area around which actors must not be registered as villagers.
struct NoRegisterArea {
    f32 x;
    f32 z;
};

// Only the fields that decompiled functions currently touch are modelled; the
// rest of the object is set up by sinit_actVillagerMgr.
struct VillagerMgrData {
    u8 _0[0x30];
    NoRegisterArea areas[2];
};

VillagerMgrData sData = {
    {},
    {
        {-3262.0f, 2567.0f},
        {4105.2f, 2362.8f},
    },
};

/// Minimum squared distance from an area for an actor to be registered.
constexpr f32 cMinDistanceSq = 90000.0f;

}  // namespace

namespace ksys::act {

VillagerMgr::VillagerMgr(const sead::Vector3f& pos) : mPosition(pos) {
    mActors.initOffset(Actor::getVillagerListNodeOffset());
}

// NON_MATCHING: the pointer increment and counter decrement in the entry cleanup loop are
// scheduled in the opposite order; the deleting destructor differs in the same way.
VillagerMgr::~VillagerMgr() {
    Entry* entry = mEntries;
    for (s32 i = mNumEntries; i != 0; ++entry, --i) {
        if (entry->request) {
            entry->request->release();
            entry->request = nullptr;
        }
    }

    if (mEntries) {
        delete[] mEntries;
        mEntries = nullptr;
        mNumEntries = 0;
    }
}

// NON_MATCHING: register allocation around the layer mask setup differs.
void VillagerMgr::init(sead::Heap* heap) {
    auto* entries = new (heap, 8, std::nothrow) Entry[cNumEntries];
    if (entries) {
        for (s32 i = 0; i < cNumEntries; ++i) {
            entries[i].id = -1;
            entries[i].request = nullptr;
        }
        mNumEntries = cNumEntries;
        mEntries = entries;
    }

    Entry* entry = mEntries;
    for (s32 i = mNumEntries; i != 0; ++entry, --i) {
        if (entry->request) {
            entry->request->release();
            entry->request = nullptr;
        }
        entry->id = -1;
    }

    mFlags = 0;
    if (GameConfig::getInstance()->mDisableVillagers)
        mFlags.setBit(5);

    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityAirWall);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityGround);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityGroundObject);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityGroundSmooth);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityGroundRough);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityNPC);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityNPC_NoHitPlayer);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityObject);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityPlayer);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityRagdoll);
    mLayerMaskBuilder.addLayer(phys::ContactLayer::EntityTree);
    mLayerMaskBuilder.removeLayer(phys::ContactLayer::EntityWater);
}

// NON_MATCHING: the position deltas are computed as additions of negated global constants.
bool VillagerMgr::registerActor(Actor* actor) {
    if (mFlags.isOnBit(5))
        return false;

    const s32 priority = sead::ThreadUtil::ConvertPriorityPlatformToSead(
        sead::ThreadMgr::instance()->getCurrentThread()->getPriority());

    if (!actor || priority > 0x10)
        return false;

    if (mActors.isNodeLinked(actor))
        return false;

    if (!actor->getLodState())
        return false;

    if (!actor->getNavMeshCharacter())
        return false;

    if (!actor->getSchedule())
        return false;

    if (!actor->getMapObject())
        return false;

    if (!actor->getMapObject()->getLinkData() && !hasTag(actor, tags::AnimalTypeDomestic))
        return false;

    if (hasTag(actor, tags::DisableRegisterVillagerMgr))
        return false;

    if (hasTag(actor, tags::HiddenKorok))
        return false;

    if (isEnemyProfile(actor) || isLargeEnemy(actor))
        return false;

    const sead::Matrix34f& mtx = actor->getMtx();
    if (sead::Mathf::square(mtx.m[2][3] - sData.areas[0].z) +
            sead::Mathf::square(mtx.m[0][3] - sData.areas[0].x) <=
        cMinDistanceSq)
        return false;
    if (sead::Mathf::square(mtx.m[2][3] - sData.areas[1].z) +
            sead::Mathf::square(mtx.m[0][3] - sData.areas[1].x) <=
        cMinDistanceSq)
        return false;

    {
        const auto lock = sead::makeScopedLock(mCS);

        mActors.pushBack(actor);
        if (!mLastVillager)
            mLastVillager = actor;
    }

    return true;
}

// NON_MATCHING: the actor list node is reached through the list offset instead of folded
// member offsets, and the pointer increment is scheduled before the counter decrement.
void VillagerMgr::unregisterActor(Actor* actor) {
    const s32 priority = sead::ThreadUtil::ConvertPriorityPlatformToSead(
        sead::ThreadMgr::instance()->getCurrentThread()->getPriority());

    if (priority > 0x10)
        return;

    if (!mActors.isNodeLinked(actor))
        return;

    const auto lock = sead::makeScopedLock(mCS);

    if (mLastVillager == actor) {
        mLastVillager = mActors.prev(actor);
        if (!mLastVillager)
            mLastVillager = mActors.back();
    }

    const u32 id = actor->getId();
    Entry* entry = mEntries;
    for (s32 i = mNumEntries; i != 0; ++entry, --i) {
        if (entry->id == id) {
            if (entry->request) {
                entry->request->release();
                entry->request = nullptr;
            }
            entry->id = -1;
            break;
        }
    }

    mActors.erase(actor);
    if (mActors.size() == 0)
        mLastVillager = nullptr;
}

}  // namespace ksys::act
