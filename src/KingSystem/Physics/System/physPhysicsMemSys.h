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
