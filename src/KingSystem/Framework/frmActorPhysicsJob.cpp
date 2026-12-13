#include "KingSystem/Framework/frmActorPhysicsJob.h"

#include <container/seadSafeArray.h>

namespace ksys::frm {

ActorPhysicsJob::~ActorPhysicsJob() = default;

// Force the emission of SafeArray<ActorPhysicsJob, 64>::~SafeArray(), which the original binary
// contains because MCMgr owns an array of these jobs. MCMgr's destructor has not been decompiled
// yet, so without this the array's destructor would not be emitted.
void forceActorPhysicsJobArray() {
    [[maybe_unused]] sead::SafeArray<ActorPhysicsJob, 64> jobs;
}

}  // namespace ksys::frm
