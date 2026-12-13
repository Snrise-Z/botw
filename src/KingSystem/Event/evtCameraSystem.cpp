#include "KingSystem/Event/evtCameraSystem.h"
#include "Game/Actor/Camera/ICamera.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"

namespace ksys::evt {

// NON_MATCHING: same logic and nearly the same size (388 vs 392 B); clang 4.0.1 assigns different
// registers and stack slots and schedules the member stores in a different order.
CameraSystem::CameraSystem(sead::Heap* heap) : mHeap(heap) {
    mDelegate.bind(this, &CameraSystem::invoked);
    mMatrix = sead::Matrix34f::ident;
    mObject = new (heap, std::nothrow) Camera;
}

CameraSystem::~CameraSystem() {
    mNames.freeBuffer();
    mHandles.freeBuffer();

    if (auto* manager = Manager::instance()) {
        if (!manager->isCameraSuspended() && manager->getCamera() &&
            manager->getCamera()->getCamera() == &mCameraAnimation) {
            Manager::instance()->getCamera()->setCamera(nullptr, sead::Matrix34f::ident);
        }
    }

    if (mObject)
        delete mObject;
}

// NON_MATCHING: same size and control flow; only register/stack-slot allocation and the
// scheduling of the temporary SafeString construction differ.
void CameraSystem::init(const char* name, const al::ByamlIter& iter,
                        ksys::res::Handle* packHandle) {
    sead::FixedSafeString<128> camera_path;
    camera_path.format("Camera/%s", name);

    mName = sead::SafeString(name);

    al::ByamlIter camera_iter;
    if (!iter.tryGetIterByKey(&camera_iter, "camera"))
        return;

    const s32 size = camera_iter.getSize();
    if (size >= 1) {
        mHandles.tryAllocBuffer(size, mHeap);
        mNames.tryAllocBuffer(size, mHeap);
    }

    mNumHandles = 0;
    for (s32 i = 0; i < size; ++i) {
        al::ByamlIter entry;
        camera_iter.tryGetIterByIndex(&entry, i);

        const char* file;
        entry.tryGetStringByKey(&file, "file");
        sead::SafeString fileName(file);
        mNames[i].copy(fileName, fileName.findIndex("."));

        sead::FixedSafeString<128> path;
        path.format("%s/%s", camera_path.cstr(), file);

        ksys::res::LoadRequest request;
        request.mRequester = "CameraSystem";
        request.mIsOnDemandLoad = true;
        request.mPackHandle = packHandle;

        mHandles[i].requestLoad(path, &request, nullptr);
        ++mNumHandles;
    }

    mStatus = 1;
}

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
