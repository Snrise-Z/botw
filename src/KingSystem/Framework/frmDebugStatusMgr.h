#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>

#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class DebugStatusMgr {
    SEAD_SINGLETON_DISPOSER(DebugStatusMgr)

public:
    DebugStatusMgr() : mArray30(0x10, mArrayBuf) {}

    bool isField20() const { return mField20; }
    bool isField22() const { return mField22; }

private:
    bool mField20 = true;         // 0x20
    bool mField21 = false;        // 0x21
    bool mField22 = false;        // 0x22
    bool mField23 = true;         // 0x23
    StringBoard mBoard28;         // 0x28
    sead::PtrArrayImpl mArray30;  // 0x30
    void* mArrayBuf[0x10];        // 0x40
    StringBoard mBoards[48];      // 0xc0
};
KSYS_CHECK_SIZE_NX150(DebugStatusMgr, 0x240);

}  // namespace ksys::frm
