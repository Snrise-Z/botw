#include "aal/AudioResource.h"

#include <basis/seadNew.h>
#include <codec/seadHashCRC32.h>
#include <heap/seadHeap.h>
#include <prim/seadEndian.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSharcArchiveRes.h>

#include "aal/AssetType.h"
#include "aal/AudioMetaReader.h"
#include "aal/MemoryPoolManager.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

// The archive used to read the "bameta" and waveform files of a resource whose buffer is not a
// BARS blob.
sead::DirectResourceFactory<sead::SharcArchiveRes> sArchiveFactory;

namespace {

constexpr u32 cMagicBars = 'B' | ('A' << 8) | ('R' << 16) | ('S' << 24);
constexpr u16 cBarsVersion = 0x101;
constexpr s32 cMaxNameLength = 0x40;
constexpr u32 cInvalidOffset = 0xffffffff;

inline u32 readTag(const void* data) {
    const auto* bytes = static_cast<const u8*>(data);
    return bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
}

const AudioMetaInfo* getMetaInfo(const void* data) {
    const auto* header = static_cast<const AudioMetaHeader*>(data);
    return reinterpret_cast<const AudioMetaInfo*>(header->mInfoOffset +
                                                  reinterpret_cast<uintptr_t>(header));
}

}  // namespace

// NON_MATCHING: the stores that initialise the AudioResource members and the
// sead::ResourceMgr::CreateArg are scheduled in a different order (the name length pair is also
// not merged into a single store); the code is otherwise identical.
AudioResource* AudioResource::create(u8* buffer, u32 bufferSize, sead::Heap* heap,
                                     const sead::SafeString& name) {
    auto* res = new (heap, 8) AudioResource;
    if (res == nullptr)
        return nullptr;

    res->mBarsData = reinterpret_cast<const BarsHeader*>(buffer);
    if (readTag(buffer) == cMagicBars) {
        const BarsHeader* header = res->mBarsData;
        res->mEntries =
            reinterpret_cast<const BarsEntry*>(buffer + header->mCount * sizeof(u32) + 0x10);
        if (sead::Endian::markToEndian(header->mBom) != sead::Endian::getHostEndian())
            return nullptr;
        if (header->mVersion != cBarsVersion)
            return nullptr;
        res->mIsBars = true;
    } else {
        res->mBarsData = nullptr;

        sead::ResourceMgr::CreateArg arg;
        arg.buffer = buffer;
        arg.file_size = bufferSize;
        arg.buffer_size = bufferSize;
        arg.factory = &sArchiveFactory;
        arg.heap = heap;
        res->mArchiveRes =
            sead::DynamicCast<sead::SharcArchiveRes>(sead::ResourceMgr::instance()->create(arg));
    }

    if (name == sead::SafeString::cEmptyString) {
        res->mFilename = &sead::SafeString::cEmptyString;
    } else {
        res->mFilename = new (heap, 8) sead::HeapSafeStringBase<char>(heap, name, 8);
        res->mOwnsFilename = true;
    }

    res->mReady = true;
    return res;
}

AudioResource::~AudioResource() {
    SystemAccessor::getSystem()->getMemoryPoolManager()->requestDetachMemoryPool(&mMemoryPool);

    if (mArchiveRes != nullptr) {
        delete mArchiveRes;
        mArchiveRes = nullptr;
    }

    if (mOwnsFilename && mFilename != nullptr) {
        delete mFilename;
        mFilename = nullptr;
    }

    if (mAssetInfos != nullptr) {
        delete mAssetInfos;
        mAssetInfos = nullptr;
    }
}

void AudioResource::setFilename(const sead::SafeString* filename) {
    mFilename = filename;
}

// NON_MATCHING: register allocation and instruction scheduling differ (the binary search index is
// kept in a register instead of being spilled, and the two stream extension blocks are laid out in
// a different order); the logic is identical.
bool AudioResource::readAssetInfo(AssetInfo* info, const sead::SafeString& name) {
    if (info == nullptr)
        return false;

    if (name.calcLength() > cMaxNameLength)
        return false;

    if (mIsBars) {
        if (mBarsData == nullptr)
            return false;
        if (!mReady)
            return false;
        if (mBarsData->mCount == 0)
            return false;

        const u32 hash = sead::HashCRC32::calcStringHash(name.cstr());

        u32 lo = 0;
        u32 hi = mBarsData->mCount;
        u32 index = 0;
        for (;;) {
            index = (lo + hi) >> 1;
            const u32 candidate = mBarsData->mHashes[index];
            if (candidate == hash)
                break;
            if (candidate >= hash) {
                if (hi == index)
                    return false;
                hi = index;
            } else {
                if (lo == index)
                    return false;
                lo = index;
            }
        }

        if (mAssetInfos != nullptr) {
            *info = mAssetInfos[index];
            return true;
        }

        const BarsEntry* entry = index < mBarsData->mCount ? &mEntries[index] : nullptr;
        const auto* bytes = reinterpret_cast<const u8*>(mBarsData);
        AudioMetaReader reader(bytes + entry->mMetaOffset, name.cstr());
        const void* data =
            entry->mParamOffset == cInvalidOffset ? nullptr : bytes + entry->mParamOffset;
        info->setup(data, &reader);
        return true;
    }

    sead::FixedSafeString<72> path;
    path.copy(name);
    path.append(sead::SafeString(".bameta"));

    if (mArchiveRes == nullptr)
        return false;

    const void* meta = mArchiveRes->getFile(path, nullptr);
    if (meta == nullptr)
        return false;

    AudioMetaReader reader(meta, name.cstr());
    if (reader.getData() == nullptr)
        return false;

    AssetType type(getMetaInfo(reader.getData())->mCategory);
    if (type == AssetType::Wave || (getMetaInfo(reader.getData())->mFlags & 0x2) != 0) {
        sead::FixedSafeString<72> streamPath;
        const void* streamData = reader.getData();
        const u8 streamCategory = streamData == nullptr ? 0xff : getMetaInfo(streamData)->mCategory;
        AssetType streamType(streamCategory);
        const s32 streamValue = streamType.getArray_();
        if (streamValue == AssetType::Stream) {
            streamPath.copy(name);
            streamPath.append(sead::SafeString(".bfstp"));
        } else if (streamValue == AssetType::Wave) {
            streamPath.copy(name);
            streamPath.append(sead::SafeString(".bfwav"));
        } else {
            return false;
        }

        sead::ArchiveRes::FileInfo fileInfo{};
        const void* data = mArchiveRes->getFile(streamPath, &fileInfo);
        if (data == nullptr || fileInfo.mLength == 0)
            return false;

        info->setup(data, &reader);
        return true;
    }

    info->setup(nullptr, &reader);
    return true;
}

}  // namespace aal
