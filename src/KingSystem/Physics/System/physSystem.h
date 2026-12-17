#pragma once

#include <Havok/Common/Base/Memory/Allocator/FreeList/hkFreeListAllocator.h>
#include <Havok/Common/Base/Memory/Allocator/hkMemoryAllocator.h>
#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadMutex.h>
#include "KingSystem/Physics/System/physFreeListMemorySystem.h"
#include "KingSystem/Physics/System/physPtrArrayMgr.h"
#include "KingSystem/Physics/System/physSystemNodePool.h"
#include "KingSystem/Physics/System/physWorld.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

class hkpWorld;

namespace sead {
class Thread;
}  // namespace sead

namespace ksys::phys {

class CollisionInfo;
class ContactLayerCollisionInfo;
class ContactLayerCollisionInfoGroup;
class ContactListener;
class ContactMgr;
class ContactPointInfo;
class GroupFilter;
class HavokMemoryAllocator;
class LayerContactPointInfo;
class MaterialTable;
class RayCastForRequest;
class RayCastRequestMgr;
class RagdollControllerKeyList;
class RagdollInstanceMgr;
class RigidBody;
class RigidBodyDividedMeshShapeMgr;
class RigidBodyRequestMgr;
class StaticCompoundMgr;
class SystemData;
class SystemGroupHandler;
class Phantom;
class SphereRigidBody;

enum class IsIndoorStage {
    No,
    Yes,
};

enum class LowPriority : bool { Yes = true, No = false };
enum class OnlyLockIfNeeded : bool { Yes = true, No = false };

class System {
    SEAD_SINGLETON_DISPOSER(System)
    System();
    virtual ~System();

public:
    float getDeltaTime() const { return mDeltaTime; }
    float getGravityScale() const { return mGravityScale; }
    const sead::Vector3f& getGravity() const { return mGravity; }
    float getTimeFactor() const { return mTimeFactor; }
    ContactMgr* getContactMgr() const { return mContactMgr; }
    StaticCompoundMgr* getStaticCompoundMgr() const { return mStaticCompoundMgr; }
    RigidBodyRequestMgr* getRigidBodyRequestMgr() const { return mRigidBodyRequestMgr; }
    RagdollInstanceMgr* getRagdollInstanceMgr() const { return mRagdollInstanceMgr; }
    SystemData* getSystemData() const { return mSystemData; }
    MaterialTable* getMaterialTable() const { return mMaterialTable; }

    bool isPaused() const;

    void initSystemData(sead::Heap* heap);

    ContactPointInfo* allocContactPointInfo(sead::Heap* heap, int num, const sead::SafeString& name,
                                            int a, int b, int c) const;
    void freeContactPointInfo(ContactPointInfo* info) const;

    LayerContactPointInfo* allocLayerContactPointInfo(sead::Heap* heap, int num, int num2,
                                                      const sead::SafeString& name, int a, int b,
                                                      int c) const;
    void freeLayerContactPointInfo(LayerContactPointInfo* info) const;

    void registerContactPointInfo(ContactPointInfo* info) const;
    // 0x000000710121696c
    void registerCollisionInfo(CollisionInfo* info) const;
    // 0x0000007101216974
    void registerContactPointLayerPair(LayerContactPointInfo* info, ContactLayer layer1,
                                       ContactLayer layer2, bool enabled);

    // 0x00000071012169a4
    CollisionInfo* allocCollisionInfo(sead::Heap* heap, const sead::SafeString& name) const;
    // 0x00000071012169ac
    void freeCollisionInfo(CollisionInfo* info) const;

    // 0x00000071012169b4
    ContactLayerCollisionInfoGroup*
    makeContactLayerCollisionInfoGroup(sead::Heap* heap, ContactLayer layer, int capacity,
                                       const sead::SafeString& name);
    // 0x00000071012169c0
    void freeContactLayerCollisionInfoGroup(ContactLayerCollisionInfoGroup* group);
    // 0x00000071012169c8
    ContactLayerCollisionInfo* trackLayerPair(ContactLayer layer_a, ContactLayer layer_b);

    // 0x0000007101216a20
    void removeRigidBodyFromContactSystem(RigidBody* body);
    // 0x0000007101216ac0
    void removePhysPtrArray(void* array);

    // 0x000000710121686c
    SystemGroupHandler* addSystemGroupHandler(ContactLayerType layer_type, int free_list_idx = 0);
    // 0x0000007101216894
    SystemGroupHandler* getSystemGroupHandler(ContactLayerType layer_type, s32 idx) const;
    // 0x00000071012168c8
    SystemGroupHandler* getSystemGroupHandler2(ContactLayerType layer_type, s64 idx) const;
    // 0x0000007101215b68
    void removeSystemGroupHandler(SystemGroupHandler* handler);

    hkpWorld* getHavokWorld(ContactLayerType type) const;

    void init(sead::Heap* heap, sead::Heap* heap2);
    void initMemorySystem(sead::Heap* heap, sead::Heap* heap2);
    void initHeaps(sead::Heap* heap, sead::Heap* heap2);
    void initBeforeStageGen(sead::Heap* heap);
    void waitForResourceCreation();
    void finalize();
    void initGroupFilterXs();

    // 0x0000007101216740
    void calc();
    // 0x000000710121677c
    void setPauseState(bool state);

    // 0x0000007101215550
    bool runJobsMaybe(const sead::SafeString& name);

    // 0x00000071012157b4
    void unregisterThread(sead::Thread* thread, bool wait);

    // 0x0000007101215754
    void lockWorld(ContactLayerType type, const char* description = nullptr, int b = 0,
                   OnlyLockIfNeeded only_lock_if_needed = OnlyLockIfNeeded::No);
    // 0x0000007101215784
    void unlockWorld(ContactLayerType type, const char* description = nullptr, int b = 0,
                     OnlyLockIfNeeded only_lock_if_needed = OnlyLockIfNeeded::No);

    // 0x0000007101216ac8
    GroupFilter* getGroupFilter(ContactLayerType type) const;

    // 0x0000007101216ae8
    RayCastForRequest* allocRayCastRequest(SystemGroupHandler* group_handler = nullptr,
                                           GroundHit ground_hit = GroundHit::HitAll);

    RagdollControllerKeyList* getRagdollCtrlKeyList() const;

    // 0x0000007101216c58
    void setRigidBodyDividedMeshShapeMgr(RigidBodyDividedMeshShapeMgr* mgr);

    // 0x00000071012167ec
    void setSensorContactListenerDisableContactPointInfoNotifications(bool value);

    // 0x0000007101216c60
    void setMagneMassScalingEnabled(bool value);
    // 0x0000007101216c74
    bool getMagneMassScalingEnabled() const;

    // 0x0000007101216ca4
    bool isActorSystemIdle() const;

    // 0x0000007101216800
    void setDisablePlayerNPCContacts(bool value);
    // 0x0000007101216814
    bool getDisablePlayerNPCContacts() const;

    // 0x000000710121682c
    void incrementWorldUnkCounter(ContactLayerType layer_type);
    // 0x000000710121684c
    void decrementWorldUnkCounter(ContactLayerType layer_type);

    bool isHavokMainHeapOom() const;

    sead::Heap* getPhysicsTempHeap(LowPriority low_priority) const;

private:
    sead::FixedPtrArray<World, 2> mWorlds;                      // 0x28
    sead::Vector3f mGravity{0.0f, -14.700001f, 0.0f};           // 0x48
    sead::Vector3f mGravityDir{0.0f, -1.0f, 0.0f};              // 0x54
    bool mPaused = false;                                       // 0x60
    bool mCalcPaused = false;                                   // 0x61
    bool mIsUpdatingPhysics = false;                            // 0x62
    u8 _63 = 0;                                                 // 0x63
    float mDeltaTime = 1.0 / 30.0;                              // 0x64
    float _68 = 1.0 / 30.0;                                     // 0x68
    float mGravityScale = 1.0;                                  // 0x6c
    float _70 = 1.0 / 30.0;                                     // 0x70
    float mTimeFactor = 1.0;                                    // 0x74
    HavokMemoryAllocator* mHavokAllocator{};                    // 0x78
    hkFreeListAllocator* mFreeListAllocator{};                  // 0x80
    hkMemoryAllocator* mHavokAllocator2{};                      // 0x88
    hkMemoryAllocator* mHavokAllocator3{};                      // 0x90
    sead::PtrArray<hkMemorySystem::RouterInfo> mMemoryRouters;  // 0x98
    sead::CriticalSection mCS;                                  // 0xa8
    FreeListMemorySystem* mFreeListMemorySystem{};              // 0xe8
    void* _f0{};
    GroupFilter* mEntityGroupFilter{};
    GroupFilter* mSensorGroupFilter{};
    sead::FixedPtrArray<GroupFilter, 2> mGroupFilters;
    sead::FixedPtrArray<ContactListener, 2> mContactListeners;
    ContactMgr* mContactMgr{};
    PhysPtrArrayMgr* mPhysPtrArrayMgr{};  // 0x150
    StaticCompoundMgr* mStaticCompoundMgr{};
    RigidBodyRequestMgr* mRigidBodyRequestMgr{};
    RagdollInstanceMgr* mRagdollInstanceMgr{};
    RigidBodyDividedMeshShapeMgr* mRigidBodyDividedMeshShapeMgr{};
    SystemData* mSystemData{};
    MaterialTable* mMaterialTable{};
    RayCastRequestMgr* mRayCastRequestMgr{};
    SphereRigidBody* mDummyBody{};   // 0x190
    void* _198{};                    // 0x198
    Phantom* mWorldBorderPhantom{};  // 0x1a0
    sead::Heap* mPhysicsSystemHeap{};
    sead::Heap* mDebugHeap{};
    sead::Heap* mPhysicsTempDefaultHeap{};
    sead::Heap* mPhysicsTempLowHeap{};
    ksys::DebugMessage mDebugMessage{"phys"};           // 0x1c8
    u8 _258[0x10]{};                                    // 0x258
    IsIndoorStage mIsIndoorStage = IsIndoorStage::No;   // 0x268
    u8 _26c[0x270 - 0x26c];                             // 0x26c
    sead::Mutex mMutex;                                 // 0x270
    sead::PtrArrayImpl mDividedMeshShapes;              // 0x2b0
    SystemGroupHandler* mSystemGroupHandlers[2][4]{};   // 0x2c0
    SystemGroupHandler* mSystemGroupHandlers2[2][2]{};  // 0x300
    u8 _320[0x330 - 0x320]{};                           // 0x320
    u32 mState = 1;                                     // 0x330
    u8 _334[0x338 - 0x334];                             // 0x334
    SystemNodePool mNodePool;                           // 0x338
    sead::Vector3f _448 = sead::Vector3f::zero;         // 0x448
    u8 _454[0x458 - 0x454];                             // 0x454
    u8* mHavokBuffers[3]{};                             // 0x458
    sead::Vector3f _470 = sead::Vector3f::zero;         // 0x470
    u8 _47c[0x480 - 0x47c];                             // 0x47c
};
KSYS_CHECK_SIZE_NX150(System, 0x480);

class ScopedWorldLock {
public:
    explicit ScopedWorldLock(ContactLayerType type, const char* description = nullptr, int unk = 0,
                             OnlyLockIfNeeded only_lock_if_needed = OnlyLockIfNeeded::No)
        : ScopedWorldLock(true, type, description, unk, only_lock_if_needed) {}

    ScopedWorldLock(bool condition, ContactLayerType type, const char* description = nullptr,
                    int unk = 0, OnlyLockIfNeeded only_lock_if_needed = OnlyLockIfNeeded::No)
        : mCondition(condition), mType(type), mDescription(description), mUnk(unk),
          mOnlyLockIfNeeded(only_lock_if_needed) {
        if (mCondition)
            System::instance()->lockWorld(mType, mDescription, mUnk, mOnlyLockIfNeeded);
    }

    ~ScopedWorldLock() {
        if (mCondition)
            System::instance()->unlockWorld(mType, mDescription, mUnk, mOnlyLockIfNeeded);
    }

    ScopedWorldLock(const ScopedWorldLock&) = delete;
    auto operator=(const ScopedWorldLock&) = delete;

private:
    bool mCondition;
    ContactLayerType mType;
    const char* mDescription;
    int mUnk;
    OnlyLockIfNeeded mOnlyLockIfNeeded;
};

}  // namespace ksys::phys
