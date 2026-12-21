#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class ArchiveRes;
class Heap;
class TaskBase;
class WorkerMgr;
}  // namespace sead

namespace ksys::gfx {

/// The arguments used to create the gsys system task. The game framework fills them in while it
/// initialises the application.
struct SystemTaskParam {
    SystemTaskParam();

    sead::TaskBase* mParent;            // 0x00
    sead::Heap* mHeap;                  // 0x08
    sead::Heap* mDebugHeap;             // 0x10
    sead::ArchiveRes* mSystemResource;  // 0x18
    sead::ArchiveRes* mResource;        // 0x20
    sead::ArchiveRes* mAppResource;     // 0x28
    sead::WorkerMgr* mFrameWorkerMgr;   // 0x30
    bool mEnableDebugHeap;              // 0x38
};
KSYS_CHECK_SIZE_NX150(SystemTaskParam, 0x40);

}  // namespace ksys::gfx
