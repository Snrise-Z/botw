#include "KingSystem/Camera/ProjLookAtCamera.h"

#include "KingSystem/Camera/CameraMgr.h"

namespace ksys {

// NON_MATCHING: sead::ObjList carries four bytes of trailing padding in this library, so the
// embedded work buffer (and the free-list nodes built in it) sit four bytes further into the
// object than in the original. The stored values, the call and the updateViewMatrix() call are
// identical; only the immediate materialisation and store grouping differ as well.
ProjLookAtCamera::ProjLookAtCamera()
    : mFlags(0), mNear(1.0f), mFar(10000.0f), mFovy(0.7853981633974483f),
      mProjectionOffset{0.0f, 0.0f} {
    mEntries.setBuffer(4, mEntryBuffer);
    updateViewMatrix();
}

// NON_MATCHING: the compiler tests the entry type against 0 before 1 and schedules the node
// advance after the branch, one instruction shorter; the unregister calls, their order and the
// list teardown are identical.
ProjLookAtCamera::~ProjLookAtCamera() {
    for (auto& entry : mEntries) {
        switch (entry.mType) {
        case 1:
            CameraMgr::instance()->__auto3(entry.mIndex);
            break;
        case 0:
            CameraMgr::instance()->__auto2(entry.mIndex);
            break;
        }
    }

    mEntries.clear();
}

}  // namespace ksys
