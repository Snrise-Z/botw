#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace ksys {
struct MesTransceiverId;
}

namespace uking {

class AreaLocationMgr {
    SEAD_SINGLETON_DISPOSER(AreaLocationMgr)

public:
    AreaLocationMgr() = default;
    virtual ~AreaLocationMgr();

    /// Returns the id of the message receiver that handles area enter/leave messages.
    ksys::MesTransceiverId* getMessageTransceiverId() const { return mMessageTransceiverId; }

    // Fields between the singleton disposer and the location name have not been decompiled yet.
    u8 _28[0x10];

    sead::FixedSafeString<256> mCurrentLocationName;  // 0x38

private:
    // 0x150: the message transceiver and the rest of the class have not been decompiled yet.
    u8 _150[0x30];
    // 0x180: the id of the manager's message transceiver (ActorMessageTransceiver::mId)
    ksys::MesTransceiverId* mMessageTransceiverId{};
};

}  // namespace uking
