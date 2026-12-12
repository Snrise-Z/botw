#include "KingSystem/Event/evtCameraSystem.h"
#include <KingSystem/Utils/Thread/LowPrioThreadMgr.h>

namespace ksys::evt {

bool CameraSystem::invoked(void*) {
    if (mNumHandles < 1) {
        mStatus = 3;
        return true;
    }

    bool ok = true;
    for (s32 i = 0; i < mNumHandles; ++i) {
        auto& handle = mHandles[i];
        handle.parseResource(nullptr);
        ok &= handle.isSuccess();
    }

    mStatus = ok ? 3 : 4;
    return true;
}

// NON_MATCHING: identical logic and instruction count; the compiler only reorders the zero stores
// for the request fields and uses different registers (scheduling/register allocation).
bool CameraSystem::finishLoad() {
    if (mStatus == 1) {
        bool ready = true;
        for (s32 i = 0; i < mNumHandles; ++i)
            ready &= mHandles[i].isReadyOrNeedsParse();

        if (ready) {
            mStatus = 2;

            ksys::LowPrioThreadMgr::Request request;
            request.lane_id = 2;
            request.flags = 4;
            request.delegate = &mDelegate;
            request.user_data = nullptr;
            request.remove_callback = nullptr;
            request.post_callback = nullptr;
            request.task = nullptr;
            request.mgr = nullptr;
            request.handle = nullptr;
            request.try_submit = false;
            ksys::frm::submitLowPriorityRequest(request);
        }
    }

    return mStatus - 1 > 1;
}

}  // namespace ksys::evt
