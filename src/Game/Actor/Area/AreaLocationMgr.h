#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {
struct MesTransceiverId;
}

namespace uking {

class AreaLocationMgr {
public:
    AreaLocationMgr();
    virtual ~AreaLocationMgr();

    void init(sead::Heap* heap);

    /// Returns the id of the message receiver that handles area enter/leave messages.
    ksys::MesTransceiverId* getMessageTransceiverId() const { return mMessageTransceiverId; }

    // 0x8: the secondary base subobjects have not been decompiled yet.
    u8 _8[0x10];

    SEAD_SINGLETON_DISPOSER(AreaLocationMgr)

public:
    sead::FixedSafeString<256> mCurrentLocationName;  // 0x38

private:
    // 0x150: the message transceiver and the rest of the class have not been decompiled yet.
    u8 _150[0x30];
    // 0x180: the id of the manager's message transceiver (ActorMessageTransceiver::mId)
    ksys::MesTransceiverId* mMessageTransceiverId{};
    // 0x188: the rest of the class (message receivers, proc links, ...) is not decompiled yet.
    u8 _188[0x12e8 - 0x188];
};
KSYS_CHECK_SIZE_NX150(AreaLocationMgr, 0x12e8);

}  // namespace uking
