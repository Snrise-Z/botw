#pragma once

#include <basis/seadTypes.h>
#include <filedevice/seadFileDevice.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/seadXmlDocument.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// Replay file helper that owns an open file handle and the XML document written to it.
class ReplayFileDevice {
public:
    virtual ~ReplayFileDevice() = default;

protected:
    /* 0x08 */ sead::Heap* mHeap{};
    /* 0x10 */ sead::FileHandle mFileHandle;
    /* 0x50 */ sead::XmlDocument* mDocument{};
    /* 0x58 */ sead::XmlElement* mElement{};
    /* 0x60 */ u8 mFlags{};
    /* 0x61 */ u8 _61[3];
    /* 0x64 */ u32 _64{};
    /* 0x68 */ u32 _68{};
    /* 0x6c */ u32 _6c{};
};
KSYS_CHECK_SIZE_NX150(ReplayFileDevice, 0x70);

}  // namespace uking
