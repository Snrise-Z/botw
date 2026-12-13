#pragma once

#include <basis/seadTypes.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadSharcArchiveRes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// Wraps a sead archive resource that has been loaded through the resource manager.
class SharcArchive {
public:
    SharcArchive();
    ~SharcArchive();

    bool initialize(sead::Heap* heap, void* data, u32 size);
    void finalize();

    /// Iterates over the entries of the archive that a SharcArchive loaded.
    class FileReader : public sead::ArchiveFileDevice {
    public:
        FileReader() : sead::ArchiveFileDevice(nullptr) {}
        ~FileReader();

        /// Moves on to the next entry. Returns false once every entry has been visited.
        bool readNext();

        sead::ArchiveRes* getArchive() const { return mArchive; }
        s32 getIndex() const { return mIndex; }
        const sead::FixedSafeString<256>& getName() const { return mName; }

    private:
        s32 mIndex = -1;                   // 0x88
        sead::DirectoryHandle mHandle;     // 0x90
        sead::FixedSafeString<256> mName;  // 0xc8
    };

    bool startFileReader(FileReader* reader) const;

    sead::ArchiveRes* mArchiveRes;  // 0x00
};
KSYS_CHECK_SIZE_NX150(SharcArchive, 0x8);

}  // namespace eui

namespace sead {

/// sead exposes the file count of a Sharc archive resource only through a protected member, so it
/// is made accessible here without changing the library.
class SharcArchiveResAccessor : public SharcArchiveRes {
public:
    s32 getFileCount() const { return mFATEntrys.size(); }
};

}  // namespace sead
