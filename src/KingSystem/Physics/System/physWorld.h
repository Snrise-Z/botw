#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

class hkpCollisionDispatcher;
class hkpWorld;

namespace sead {
class Heap;
}

namespace ksys::phys {

class ContactListener;
class GroupFilter;
class World;

/// Sizes and gravity used to create the physics worlds.
struct WorldCreateInfo {
    float world_size;         // 0x00
    float world_size_margin;  // 0x04
    sead::Vector3f gravity;   // 0x08
};

/// Everything needed to create a single physics World.
struct HkpWorldCreateInfo {
    ContactListener* listener;    // 0x00
    GroupFilter* group_filter;    // 0x08
    ContactLayerType layer_type;  // 0x10
    float world_size;             // 0x14
    float world_size_margin;      // 0x18
    sead::Vector3f gravity;       // 0x1c
};

/// Creates a World and its hkpWorld.
World* createHkpWorldStuff_0(const HkpWorldCreateInfo& info, sead::Heap* heap);

/// A Havok physics world together with the state the physics system keeps for it.
class World {
public:
    World();
    virtual ~World();

    hkpWorld* getHavokWorld() const { return mHavokWorld; }

    void lockCS(const char* description, int unk, bool only_lock_if_needed);
    void unlockCS(const char* description, int unk, bool only_lock_if_needed);

private:
    hkpWorld* mHavokWorld = nullptr;  // 0x08
    void* _10{};
    void* _18{};
    void* _20{};
    void* _28{};
    sead::CriticalSection mCS;  // 0x30
    u32 _70{};
    u32 _74{};
    u32 _78{};
    u8 _7c[0x80 - 0x7c];
};
KSYS_CHECK_SIZE_NX150(World, 0x80);

}  // namespace ksys::phys
