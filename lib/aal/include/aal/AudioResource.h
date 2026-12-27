#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include "KingSystem/Utils/Types.h"

#include "aal/AssetInfo.h"
#include "aal/IAssetInfoReadable.h"
#include "aal/MemoryPool.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// An audio resource that resolves asset names to metadata.
///
/// The resource either wraps a "BARS" metadata buffer loaded into memory or a Sharc archive that
/// stores the per-asset "bameta" and waveform files. Which of the two is used is decided by
/// create() from the contents of the buffer it is handed.
class AudioResource : public IAssetInfoReadable {
public:
    /// Builds a resource from `buffer`. The buffer is inspected to decide whether it is a BARS
    /// blob or a Sharc archive; ownership of the buffer stays with the caller.
    static AudioResource* create(u8* buffer, u32 bufferSize, sead::Heap* heap,
                                 const sead::SafeString& name);

    ~AudioResource() override;

    void setFilename(const sead::SafeString* filename);

    bool readAssetInfo(AssetInfo* info, const sead::SafeString& name) override;

    struct DataRange {
        const void* data;
        size_t size;
    };

    /// Address range used to find waves backed by this resource when it is released.
    DataRange getDataRange() const {
        if (mArchiveRes)
            return {mArchiveRes->getRawData(), mArchiveRes->getRawSize()};
        if (mBarsData)
            return {mBarsData, mBarsData->mFileSize};
        return {};
    }

private:
    /// Header at the start of a "BARS" metadata blob.
    struct BarsHeader {
        u32 mMagic;     // 0x00
        u32 mFileSize;  // 0x04
        u16 mBom;       // 0x08
        u16 mVersion;   // 0x0a
        u32 mCount;     // 0x0c
        u32 mHashes[];  // 0x10, followed by mCount BarsEntry records
    };

    /// Entry locating the metadata and waveform parameter records of one asset.
    struct BarsEntry {
        u32 mMetaOffset;   // 0x00
        u32 mParamOffset;  // 0x04
    };

    const BarsHeader* mBarsData = nullptr;        // 0x08
    const BarsEntry* mEntries = nullptr;          // 0x10
    const sead::SafeString* mFilename = nullptr;  // 0x18
    bool mReady = false;                          // 0x20
    bool mOwnsFilename = false;                   // 0x21
    AssetInfo* mAssetInfos = nullptr;             // 0x28
    MemoryPool mMemoryPool;                       // 0x30
    bool mIsBars = false;                         // 0x98
    sead::ArchiveRes* mArchiveRes = nullptr;      // 0xa0
};

KSYS_CHECK_SIZE_NX150(AudioResource, 0xa8);

}  // namespace aal
