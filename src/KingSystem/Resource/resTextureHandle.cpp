#include "KingSystem/Resource/resTextureHandle.h"

#include <thread/seadAtomic.h>
#include "KingSystem/Resource/resSystem.h"

namespace ksys::res {

/// Number of texture handles that currently exist.
static sead::Atomic<u32> sNumInstances;

TextureHandle::TextureHandle() {
    sNumInstances.increment();
}

TextureHandle::~TextureHandle() {
    sNumInstances.decrement();

    if (mFlags.isOn(Flag::InUse)) {
        if (mTaskHandle.hasTask()) {
            mTaskHandle.removeTaskFromQueue();
            const auto status = mTaskHandle.getStatus();
            mTaskHandle.finalize();
            if (status == ksys::ManagedTaskHandle::Status::TaskRemoved) {
                stubbedLogFunction();
                return;
            }
        }

        // The handle may have been detached while the task was being removed, so the flag is
        // checked again before asking the manager to invalidate the handle.
        if (mFlags.isOn(Flag::InUse)) {
            TextureHandleMgr::InvalidateArg arg;
            arg.mWait = true;
            arg.mSynchronous = false;
            arg.mHandle = this;
            TextureHandleMgr::sInstance->invalidateUser(arg);
        }
    }
}

}  // namespace ksys::res
