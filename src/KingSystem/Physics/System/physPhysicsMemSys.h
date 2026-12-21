#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace sead {
class Thread;
}  // namespace sead

namespace ksys::phys {

/// The Havok AI memory system used to run nav mesh jobs.
class PhysicsMemSys {
public:
    static PhysicsMemSys* instance() { return sInstance; }

    void runJobsMaybe(const sead::SafeString& name);
    void destroyThread(sead::Thread* thread, bool x);

private:
    static PhysicsMemSys* sInstance;
};

}  // namespace ksys::phys

/// The main Havok memory system. Unlike ksys::phys::PhysicsMemSys it is a global-hostio object
/// created lazily; ksys::preInitializeApp is its only caller.
class PhysicsMemSys2 {
public:
    static PhysicsMemSys2* init(sead::Heap* heap);
};
