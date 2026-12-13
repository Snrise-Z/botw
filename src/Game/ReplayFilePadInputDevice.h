#pragma once

#include <filedevice/seadFileDevice.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/PadInputDevice.h"
#include "Game/seadXmlDocument.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Pad input device backed by a replay file.
class ReplayFilePadInputDevice : public PadInputDevice {
    SEAD_RTTI_OVERRIDE(ReplayFilePadInputDevice, PadInputDevice)
public:
    ReplayFilePadInputDevice() = default;
    ~ReplayFilePadInputDevice() override;

private:
    /* 0x480 */ sead::FileHandle mFileHandle;
    /* 0x4c0 */ sead::XmlDocument* mDocument{};
    /* 0x4c8 */ u8 _4c8[0x1d];
    /* 0x4e5 */ bool mOwnsDocument{};
    /* 0x4e6 */ u8 _4e6[2];
};
KSYS_CHECK_SIZE_NX150(ReplayFilePadInputDevice, 0x4e8);

}  // namespace uking
