#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Queues player position uploads to the save server.
class PosTrackerUploadScheduler {
public:
    PosTrackerUploadScheduler();
    ~PosTrackerUploadScheduler();

private:
    void* _0 = nullptr;                                                  // 0x00
    void* _8 = nullptr;                                                  // 0x08
    void* _10 = nullptr;                                                 // 0x10
    u16 _18 = 0;                                                         // 0x18
    u32 _1c = 0;                                                         // 0x1c
    sead::Delegate1R<PosTrackerUploadScheduler, void*, bool> mDelegate;  // 0x20
    u8 _40[0x8];                                                         // 0x40
};
KSYS_CHECK_SIZE_NX150(PosTrackerUploadScheduler, 0x48);

}  // namespace uking
