#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <thread/seadThreadUtil.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadAsyncPatternRumbleThread.h"

namespace ksys::frm {

class RumbleThread : public sead::AsyncPatternRumbleThread {
public:
    explicit RumbleThread(sead::Heap* heap)
        : sead::AsyncPatternRumbleThread(heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(8)) {
    }

    ~RumbleThread() override;
};
KSYS_CHECK_SIZE_NX150(RumbleThread, 0x160);

}  // namespace ksys::frm
