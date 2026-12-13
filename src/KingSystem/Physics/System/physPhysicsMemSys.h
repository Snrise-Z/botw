#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace ksys::phys {

/// The Havok AI memory system used to run nav mesh jobs.
class PhysicsMemSys {
public:
    static PhysicsMemSys* instance() { return sInstance; }

    void runJobsMaybe(const sead::SafeString& name);

private:
    static PhysicsMemSys* sInstance;
};

}  // namespace ksys::phys
