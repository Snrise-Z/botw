#pragma once

#include <basis/seadTypes.h>
#include <resource/seadArchiveRes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// Wraps a sead archive resource that has been loaded through the resource manager.
/// Only the members and methods used by eui::MessageMgr are declared here.
class SharcArchive {
public:
    SharcArchive();
    ~SharcArchive();

    bool initialize(sead::Heap* heap, void* data, u32 size);
    void finalize();

    class FileReader;

    bool startFileReader(FileReader* reader) const;

    sead::ArchiveRes* mArchiveRes;  // 0x00
};
KSYS_CHECK_SIZE_NX150(SharcArchive, 0x8);

}  // namespace eui
