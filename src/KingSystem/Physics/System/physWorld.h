#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

class hkpWorld;

namespace ksys::phys {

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
