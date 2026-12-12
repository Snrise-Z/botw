#pragma once

#include <basis/seadTypes.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace uking::frm {

class SoundCalcThread : public sead::Thread {
public:
    SoundCalcThread(sead::Heap* heap, sead::Heap* thread_heap);

    void calc_(sead::MessageQueue::Element msg) override;

private:
    sead::Heap* mHeap;  // 0x100
};
KSYS_CHECK_SIZE_NX150(SoundCalcThread, 0x108);

}  // namespace uking::frm
