#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Manages the ice blocks created with the ice maker rune.
class IceMakerMgr : public ksys::ActorMessageTransceiver::IHandler {
    SEAD_SINGLETON_DISPOSER(IceMakerMgr)

public:
    virtual ~IceMakerMgr();

    bool isCooldownActive();
    f32 getCooldownRate();

    // TODO: the rest of the class has not been decompiled yet.

private:
    // FIXME: incomplete
    u8 _30[0x190 - 0x30];
};
KSYS_CHECK_SIZE_NX150(IceMakerMgr, 0x190);

}  // namespace uking
