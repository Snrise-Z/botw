#include "KingSystem/Physics/System/physSystem.h"
#include <Havok/Common/Base/Memory/Router/hkMemoryRouter.h>
#include <heap/seadExpHeap.h>
#include <heap/seadFrameHeap.h>
#include <heap/seadHeap.h>
#include <thread/seadThread.h>
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Physics/Cloth/physClothResource.h"
#include "KingSystem/Physics/Ragdoll/physRagdollControllerKeyList.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstanceMgr.h"
#include "KingSystem/Physics/Ragdoll/physRagdollResource.h"
#include "KingSystem/Physics/RigidBody/TeraMesh/physTeraMeshRigidBodyResource.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyRequestMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyResource.h"
#include "KingSystem/Physics/SupportBone/physSupportBoneResource.h"
#include "KingSystem/Physics/System/physContactListener.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Physics/System/physGroupFilter.h"
#include "KingSystem/Physics/System/physHavokMemoryAllocator.h"
#include "KingSystem/Physics/System/physLayerContactPointInfo.h"
#include "KingSystem/Physics/System/physMaterialTable.h"
#include "KingSystem/Physics/System/physRayCastRequestMgr.h"
#include "KingSystem/Physics/System/physSensorGroupFilter.h"
#include "KingSystem/Physics/System/physStaticCompound.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystemData.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resSystem.h"

namespace ksys::phys {

SEAD_SINGLETON_DISPOSER_IMPL(System)

System::~System() {
    if (mStaticCompoundMgr) {
        delete mStaticCompoundMgr;
        mStaticCompoundMgr = nullptr;
    }

    if (mRigidBodyRequestMgr) {
        delete mRigidBodyRequestMgr;
        mRigidBodyRequestMgr = nullptr;
    }

    if (mRagdollInstanceMgr) {
        delete mRagdollInstanceMgr;
        mRagdollInstanceMgr = nullptr;
    }

    if (mHavokAllocator) {
        delete mHavokAllocator;
        mHavokAllocator = nullptr;
    }

    if (mFreeListAllocator) {
        delete mFreeListAllocator;
        mFreeListAllocator = nullptr;
    }

    if (mHavokAllocator2) {
        delete mHavokAllocator2;
        mHavokAllocator2 = nullptr;
    }

    if (mHavokAllocator3) {
        delete mHavokAllocator3;
        mHavokAllocator3 = nullptr;
    }

    if (mContactMgr) {
        delete mContactMgr;
        mContactMgr = nullptr;
    }

    if (mPhysPtrArrayMgr) {
        mPhysPtrArrayMgr->destroy();
        mPhysPtrArrayMgr = nullptr;
    }

    finalize();

    if (mEntityGroupFilter)
        mEntityGroupFilter->destroy();
    if (mSensorGroupFilter)
        mSensorGroupFilter->destroy();

    if (mHavokBuffers[0]) {
        delete[] mHavokBuffers[0];
        mHavokBuffers[0] = nullptr;
    }
    if (mHavokBuffers[1]) {
        delete[] mHavokBuffers[1];
        mHavokBuffers[1] = nullptr;
    }
    if (mHavokBuffers[2]) {
        delete[] mHavokBuffers[2];
        mHavokBuffers[2] = nullptr;
    }
}

void System::removePhysPtrArray(void* array) {
    mPhysPtrArrayMgr->removePhysPtrArray(array);
}

void System::initMemorySystem(sead::Heap* heap, sead::Heap* heap2) {
    if (mHavokAllocator)
        return;

    mHavokAllocator =
        new (heap->alloc(sizeof(HavokMemoryAllocator), 0x10)) HavokMemoryAllocator(0x10);
    mFreeListAllocator = new (heap->alloc(sizeof(hkFreeListAllocator), 0x10)) hkFreeListAllocator();
    initHeaps(heap, heap2);
}

void System::initHeaps(sead::Heap* heap, sead::Heap* heap2) {
    mHavokAllocator->initDualHeap(heap, heap2, 0x2d00000, "HavokMainHeap");
    mFreeListAllocator->init(mHavokAllocator, nullptr, nullptr);
    mFreeListAllocator->m_baseAllocator = mHavokAllocator;

    mPhysicsSystemHeap = sead::ExpHeap::create(0x24000, "PhysicsSystem", heap, 8,
                                               sead::Heap::cHeapDirection_Forward, true);
    mPhysicsTempDefaultHeap = sead::FrameHeap::create(0x60000, "PhysicsTempDefault", heap, 8,
                                                      sead::Heap::cHeapDirection_Forward, true);
    mPhysicsTempDefaultHeap->mFlag.changeBit(sead::Heap::Flag::cDisposing, true);
    mPhysicsTempLowHeap = sead::ExpHeap::create(0x30000, "PhysicsTempLow", heap, 8,
                                                sead::Heap::cHeapDirection_Forward, true);

    mFreeListMemorySystem = new (heap->alloc(sizeof(FreeListMemorySystem), 0x10))
        FreeListMemorySystem(mFreeListAllocator, mFreeListAllocator, nullptr, 5);
    hkMemorySystem::replaceInstance(mFreeListMemorySystem);

    auto* main_router =
        mFreeListMemorySystem->mainInit(hkMemorySystem::InitArgs(0x200000, 0x8000), 3);
    mMemoryRouters.allocBuffer(0x1c, heap, 8);
    for (int i = 0; i < mMemoryRouters.capacity(); ++i) {
        hkMemoryRouter* router;
        hkUint32 is_main = 0;
        hkMemoryRouter* reserved = nullptr;
        if (i == 0) {
            router = main_router;
            reserved = hkMemorySystem::getInstance().getMainRouter();
            is_main = 1;
        } else {
            router = new (heap->alloc(sizeof(hkMemoryRouter), 0x10)) hkMemoryRouter();
        }

        mMemoryRouters.pushBack(new (heap) hkMemorySystem::RouterInfo{router, reserved, is_main});
    }
}

// NON_MATCHING: the compiler only orders and widens the zero stores for mGravity/mGravityDir
// and the mNodePool free list differently; the initialised values and the resulting object
// state are identical.
System::System() = default;

bool System::isPaused() const {
    return mPaused;
}

void System::setPauseState(bool state) {
    mPaused = state;
}

void System::calc() {
    mPhysicsTempDefaultHeap->freeAll();
    mPhysicsTempDefaultHeap->mFlag.changeBit(sead::Heap::Flag::cDisposing, true);
}

hkpWorld* System::getHavokWorld(ContactLayerType type) const {
    return mWorlds[static_cast<s32>(type)]->getHavokWorld();
}

void System::lockWorld(ContactLayerType type, const char* description, int b,
                       OnlyLockIfNeeded only_lock_if_needed) {
    mWorlds[static_cast<s32>(type)]->lockCS(description, b,
                                            only_lock_if_needed == OnlyLockIfNeeded::Yes);
}

void System::unlockWorld(ContactLayerType type, const char* description, int b,
                         OnlyLockIfNeeded only_lock_if_needed) {
    mWorlds[static_cast<s32>(type)]->unlockCS(description, b,
                                              only_lock_if_needed == OnlyLockIfNeeded::Yes);
}

void System::initBeforeStageGen(sead::Heap* heap) {
    mContactMgr->initContactPointPool(heap, mIsIndoorStage);
}

void System::waitForResourceCreation() {
    if (mStaticCompoundMgr)
        mStaticCompoundMgr->resetExtraTransformsAndApply();
}

void System::finalize() {
    for (s32 layer = 0; layer < 2; ++layer) {
        for (int i = 0; i < 4; ++i) {
            auto* handler = mSystemGroupHandlers[layer][i];
            mGroupFilters[static_cast<s32>(handler->getLayerType())]->removeSystemGroupHandler(
                handler);
            mSystemGroupHandlers[layer][i] = nullptr;
        }
        for (int i = 0; i < 2; ++i) {
            auto* handler = mSystemGroupHandlers2[layer][i];
            mGroupFilters[static_cast<s32>(handler->getLayerType())]->removeSystemGroupHandler(
                handler);
            mSystemGroupHandlers2[layer][i] = nullptr;
        }
    }
}

void System::initGroupFilterXs() {
    mSystemGroupHandlers[0][0] = getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(0);
    mSystemGroupHandlers[0][1] = getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(0);
    mSystemGroupHandlers[0][2] = getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(0);
    mSystemGroupHandlers[0][3] = getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(0);
    mSystemGroupHandlers2[0][0] =
        getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(1);
    mSystemGroupHandlers2[0][1] =
        getGroupFilter(ContactLayerType::Entity)->addSystemGroupHandler(1);

    mSystemGroupHandlers[1][0] = getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(0);
    mSystemGroupHandlers[1][1] = getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(0);
    mSystemGroupHandlers[1][2] = getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(0);
    mSystemGroupHandlers[1][3] = getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(0);
    mSystemGroupHandlers2[1][0] =
        getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(1);
    mSystemGroupHandlers2[1][1] =
        getGroupFilter(ContactLayerType::Sensor)->addSystemGroupHandler(1);
}

void System::initSystemData(sead::Heap* heap) {
    res::registerEntryFactory(new (heap) res::EntryFactory<RigidBodyResource>(1.0, 0x400), "hkrb");
    res::registerEntryFactory(new (heap) res::EntryFactory<RagdollResource>(1.0, 0x400), "hkrg");
    res::registerEntryFactory(new (heap) res::EntryFactory<SupportBoneResource>(1.0, 0x100000),
                              "bphyssb");
    res::registerEntryFactory(new (heap) res::EntryFactory<ClothResource>(2.0, 0x2800), "hkcl");
    res::registerEntryFactory(new (heap) res::EntryFactory<StaticCompound>(1.3, 0x40000), "hksc");
    res::registerEntryFactory(new (heap) res::EntryFactory<TeraMeshRigidBodyResource>(1.0, 0x800),
                              "hktmrb");
    res::registerEntryFactory(new (heap) res::EntryFactory<RagdollControllerKeyList>(1.0, 0x4000),
                              "brgcon");

    mEntityGroupFilter = EntityGroupFilter::make(FirstEntity, LastEntity, heap);
    mSensorGroupFilter = SensorGroupFilter::make(LastSensor, heap);
    mGroupFilters.pushBack(mEntityGroupFilter);
    mGroupFilters.pushBack(mSensorGroupFilter);

    mContactMgr = new (heap) ContactMgr;
    if (mContactMgr)
        mContactMgr->init(heap);

    mMaterialTable = new (heap) MaterialTable;

    mSystemData = new (heap) SystemData;
    mSystemData->load(mPhysicsSystemHeap, mEntityGroupFilter, mSensorGroupFilter, mMaterialTable,
                      mContactMgr);
}

void System::removeSystemGroupHandler(SystemGroupHandler* handler) {
    mGroupFilters[static_cast<s32>(handler->getLayerType())]->removeSystemGroupHandler(handler);
}

ContactPointInfo* System::allocContactPointInfo(sead::Heap* heap, int num,
                                                const sead::SafeString& name, int a, int b,
                                                int c) const {
    return mContactMgr->makeContactPointInfo(heap, num, name, a, b, c);
}

void System::freeContactPointInfo(ContactPointInfo* info) const {
    mContactMgr->freeContactPointInfo(info);
}

CollisionInfo* System::allocCollisionInfo(sead::Heap* heap, const sead::SafeString& name) const {
    return mContactMgr->makeCollisionInfo(heap, name);
}

void System::freeCollisionInfo(CollisionInfo* info) const {
    mContactMgr->freeCollisionInfo(info);
}

ContactLayerCollisionInfoGroup*
System::makeContactLayerCollisionInfoGroup(sead::Heap* heap, ContactLayer layer, int capacity,
                                           const sead::SafeString& name) {
    return mContactMgr->makeContactLayerCollisionInfoGroup(heap, layer, capacity, name);
}

void System::freeContactLayerCollisionInfoGroup(ContactLayerCollisionInfoGroup* group) {
    mContactMgr->freeContactLayerCollisionInfoGroup(group);
}

GroupFilter* System::getGroupFilter(ContactLayerType type) const {
    return mGroupFilters[static_cast<s32>(type)];
}

RayCastForRequest* System::allocRayCastRequest(SystemGroupHandler* group_handler,
                                               GroundHit ground_hit) {
    return mRayCastRequestMgr->allocRequest(group_handler, ground_hit);
}

SystemGroupHandler* System::addSystemGroupHandler(ContactLayerType layer_type, int free_list_idx) {
    return getGroupFilter(layer_type)->addSystemGroupHandler(free_list_idx);
}

LayerContactPointInfo* System::allocLayerContactPointInfo(sead::Heap* heap, int num, int num2,
                                                          const sead::SafeString& name, int a,
                                                          int b, int c) const {
    return mContactMgr->makeLayerContactPointInfo(heap, num, num2, name, a, b, c);
}

void System::freeLayerContactPointInfo(LayerContactPointInfo* info) const {
    mContactListeners[static_cast<s32>(info->getLayerType())]->removeLayerPairsForContactPointInfo(
        info);
    mContactMgr->freeContactPointInfo(info);
}

void System::registerContactPointInfo(ContactPointInfo* info) const {
    mContactMgr->registerContactPointInfo(info);
}

void System::registerContactPointLayerPair(LayerContactPointInfo* info, ContactLayer layer1,
                                           ContactLayer layer2, bool enabled) {
    mContactListeners[static_cast<s32>(info->getLayerType())]->addLayerPairForContactPointInfo(
        info, layer1, layer2, enabled);
}

ContactLayerCollisionInfo* System::trackLayerPair(ContactLayer layer_a, ContactLayer layer_b) {
    return mContactListeners[static_cast<s32>(getContactLayerType(layer_a))]->trackLayerPair(
        layer_a, layer_b);
}

RagdollControllerKeyList* System::getRagdollCtrlKeyList() const {
    if (!mSystemData)
        return nullptr;
    return mSystemData->getRagdollCtrlKeyList();
}

void System::setRigidBodyDividedMeshShapeMgr(RigidBodyDividedMeshShapeMgr* mgr) {
    mRigidBodyDividedMeshShapeMgr = mgr;
}

void System::setSensorContactListenerDisableContactPointInfoNotifications(bool value) {
    mContactListeners.unsafeAt(1)->setDisableContactPointInfoNotifications(value);
}

void System::setMagneMassScalingEnabled(bool value) {
    mContactListeners.unsafeAt(0)->setMagneMassScalingEnabled(value);
}

bool System::getMagneMassScalingEnabled() const {
    return mContactListeners.unsafeAt(0)->getMagneMassScalingEnabled();
}

void System::setDisablePlayerNPCContacts(bool value) {
    mContactListeners.unsafeAt(0)->setDisablePlayerNPCContacts(value);
}

bool System::getDisablePlayerNPCContacts() const {
    return mContactListeners.unsafeAt(0)->getDisablePlayerNPCContacts();
}

bool System::isActorSystemIdle() const {
    const bool is_idle = mIsUpdatingPhysics ? true : mCalcPaused;
    const auto* mgr = act::BaseProcMgr::instance();
    if (!mgr)
        return true;
    return is_idle | (mgr->getStatus() != act::BaseProcMgr::Status::ProcessingActorJobs);
}

void System::removeRigidBodyFromContactSystem(RigidBody* body) {
    const auto type = getContactLayerType(body->getContactLayer());
    if (mPaused)
        mContactMgr->removeContactPointsWithBody(body);
    mContactListeners[static_cast<s32>(type)]->unregisterCollisionWithBody(body);
    mContactMgr->removeCollisionEntriesWithBody(body);
    mContactMgr->removeImpulseEntriesWithBody(body);
}

bool System::isHavokMainHeapOom() const {
    return static_cast<f32>(mHavokAllocator->getHeapFreeSize()) /
               static_cast<f32>(mHavokAllocator->getHeapSize()) <
           0.05f;
}

sead::Heap* System::getPhysicsTempHeap(LowPriority low_priority) const {
    if (low_priority != LowPriority::No ||
        sead::ThreadMgr::instance()->getCurrentThread()->getPriority() >
            sead::Thread::cDefaultPriority)
        return mPhysicsTempLowHeap;

    if (mPhysicsTempDefaultHeap->getMaxAllocatableSize(8) <= 0x2800)
        mPhysicsTempDefaultHeap->dump();

    return mPhysicsTempDefaultHeap;
}

}  // namespace ksys::phys
