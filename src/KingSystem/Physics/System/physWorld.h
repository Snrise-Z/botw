#pragma once

#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

class hkpWorld;
class hkJobQueue;

namespace sead {
class Heap;
}

namespace ksys::phys {

class ContactListener;
class GroupFilter;
class HavokWorkerThreadPool;
class World;

// 0x00000071012b37a4
void havokThreadsStuff_0(World* world, sead::Heap* heap);

/// A Havok physics world together with the state the physics system keeps for it.
class World {
public:
    /// Arguments used to create a physics world.
    struct CreateArg {
        ContactListener* contact_listener{};  // 0x00
        GroupFilter* group_filter{};          // 0x08
        ContactLayerType layer_type{};        // 0x10
    };

    World();
    virtual ~World();

    /// Allocates and constructs a physics world.
    static World* create(const CreateArg& arg, sead::Heap* heap);

    hkpWorld* getHavokWorld() const { return mHavokWorld; }

    void lockCS(const char* description, int unk, bool only_lock_if_needed);
    void unlockCS(const char* description, int unk, bool only_lock_if_needed);

private:
    friend void havokThreadsStuff_0(World* world, sead::Heap* heap);
    friend void createHkpWorldStuff(World* world, const World::CreateArg& arg, sead::Heap* heap);

    hkpWorld* mHavokWorld = nullptr;       // 0x08
    ContactListener* mContactListener{};   // 0x10
    GroupFilter* mGroupFilter{};           // 0x18
    HavokWorkerThreadPool* mThreadPool{};  // 0x20
    hkJobQueue* mJobQueue{};               // 0x28
    sead::CriticalSection mCS;             // 0x30
    u32 _70{};                             // 0x70
    /// Number of physics queries currently in progress against this world.
    sead::Atomic<u32> mNumQueries{};  // 0x74
    ContactLayerType mLayerType;      // 0x78
};
KSYS_CHECK_SIZE_NX150(World, 0x80);

// 0x00000071012b3948
void createHkpWorldStuff(World* world, const World::CreateArg& arg, sead::Heap* heap);

}  // namespace ksys::phys
