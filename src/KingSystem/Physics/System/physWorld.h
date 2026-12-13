#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

class hkpWorld;

namespace sead {
class Heap;
}

namespace ksys::phys {

class World;

// 0x00000071012b37a4
void havokThreadsStuff_0(World* world, sead::Heap* heap);

/// A Havok physics world together with the state the physics system keeps for it.
class World {
public:
    /// Arguments used to create a physics world.
    struct CreateArg {
        void* _00{};                    // 0x00
        void* _08{};                    // 0x08
        ContactLayerType layer_type{};  // 0x10
    };

    World();
    virtual ~World();

    /// Allocates and constructs a physics world.
    static World* create(const CreateArg& arg, sead::Heap* heap);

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
    u32 _78;
    u8 _7c[0x80 - 0x7c];
};
KSYS_CHECK_SIZE_NX150(World, 0x80);

// 0x00000071012b3948
void createHkpWorldStuff(World* world, const World::CreateArg& arg, sead::Heap* heap);

}  // namespace ksys::phys
