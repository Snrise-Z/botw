#pragma once

#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <resource/seadArchiveRes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// sead::ArchiveFileDevice remembers the archive it was constructed with in a protected member,
/// but the game mounts the archive on a file device that is constructed earlier. This subclass
/// exposes that member; it adds no data of its own.
class ArchiveFileDevice : public sead::ArchiveFileDevice {
public:
    using sead::ArchiveFileDevice::ArchiveFileDevice;

    sead::ArchiveRes* getArchive() const { return mArchive; }
    void setArchive(sead::ArchiveRes* archive) { mArchive = archive; }
};
KSYS_CHECK_SIZE_NX150(ArchiveFileDevice, 0x88);

}  // namespace ksys::res
