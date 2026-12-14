#pragma once

#include <cstdint>

// Declaration for nn::ui2d::ArcExtractor, which reads the files stored in a relocated ui2d
// archive. The nnware headers in this repository do not model it yet, but the decompiled eui UI
// code uses it.

namespace nn::ui2d {

/// Location of a file inside a ui2d archive.
struct ArcFileInfo {
    int32_t mOffset;  // 0x00  offset of the file data from the start of the archive
    int32_t mSize;    // 0x04  size of the file data
};

/// Reads the files that are stored in a relocated ui2d archive.
class ArcExtractor {
public:
    ArcExtractor(const void* archiveData);
    ~ArcExtractor();

    /// Number of files the archive contains.
    int32_t GetFileCount() const;

    /// Id of the file with the given path, or -1 if the archive has no such file.
    int32_t ConvertPathToEntryId(const char* path) const;

    /// Fills in info and returns the data of the file with the given id, or null if the id is out
    /// of range.
    void* GetFileFast(ArcFileInfo* info, int32_t entryId);

    /// Relocates the archive back so that the memory it occupies can be freed.
    static void Unrelocate(const void* archiveData);

private:
    void PrepareArchive(const void* archiveData);

    const void* mArchiveData;  // 0x00
    const void* mSfat;         // 0x08  file allocation table header
    const void* mSfnt;         // 0x10  file name table data
    const void* mFileNodes;    // 0x18  file allocation table entries
    int32_t mFileCount;        // 0x20
    const void* mFileData;     // 0x28  start of the file data
    uint32_t mIsLittleEndian;  // 0x30  entries need to be byte-swapped when this is zero
};

static_assert(sizeof(ArcExtractor) == 0x38, "ArcExtractor size");

}  // namespace nn::ui2d
