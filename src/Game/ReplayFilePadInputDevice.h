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
    ReplayFilePadInputDevice();
    ~ReplayFilePadInputDevice() override;

    void sampleInputsFromCallbacks() override;

private:
    /* 0x480 */ sead::FileHandle mFileHandle;
    /* 0x4c0 */ sead::XmlDocument* mDocument{};

    /// Root/current element of mDocument; zero-initialized by the constructor.
    sead::XmlElement* mElement{};  // 0x4c8
    /// Flags; zero-initialized by the constructor.
    u32 mFlags{};  // 0x4d0

    // No decompiled code accesses this region yet; it is only zero-initialized by the constructor.
    /* 0x4d4 */ u8 _4d4[0x10];
    /* 0x4e4 */ bool _4e4{};

    /// Whether the device owns mDocument and must delete it.
    bool mOwnsDocument{};  // 0x4e5
    /* 0x4e6 */ u8 _4e6[2];
};
KSYS_CHECK_SIZE_NX150(ReplayFilePadInputDevice, 0x4e8);

}  // namespace uking
