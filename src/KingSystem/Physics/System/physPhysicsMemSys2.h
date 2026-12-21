#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

/// The main Havok memory system. Unlike ksys::phys::PhysicsMemSys it is a global-hostio object
/// that is created lazily; ksys::preInitializeApp is its only caller.
class PhysicsMemSys2 {
public:
    static PhysicsMemSys2* init(sead::Heap* heap);
};
