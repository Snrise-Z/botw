#include "aal/AudioMetaReader.h"

#include <prim/seadEndian.h>

#include "aal/AudioMetaEntry.h"
#include "aal/AudioMetaEntryTable.h"
#include "aal/AudioMetaInfo.h"
#include "aal/AudioMetaParam.h"
#include "aal/AudioMetaParamTable.h"

namespace aal {

namespace {

// The magic is read from raw bytes so that it does not depend on the file's byte order.
constexpr u32 cMagicAmta = 'A' | ('M' << 8) | ('T' << 16) | ('A' << 24);

inline u32 readTag(const u8* data) {
    return data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
}

// AMTA stores offsets to its records as self-relative offsets.
template <typename T>
inline T* getRecord(void* base, u32 offset) {
    return reinterpret_cast<T*>(offset + reinterpret_cast<uintptr_t>(base));
}

template <typename T>
inline const T* getRecord(const void* base, u32 offset) {
    return reinterpret_cast<const T*>(offset + reinterpret_cast<uintptr_t>(base));
}

inline void swapInfoFields(AudioMetaInfo* info) {
    info->mNameHash = sead::Endian::swapU32(info->mNameHash);
    info->mVolume = sead::Endian::swapU32(info->mVolume);
    info->mSampleRate = sead::Endian::swapU32(info->mSampleRate);
    info->mLoopStart = sead::Endian::swapU32(info->mLoopStart);
    info->mLoopEnd = sead::Endian::swapU32(info->mLoopEnd);
}

inline void swapEntryTable(AudioMetaEntryTable* table, bool swapHead) {
    if (swapHead)
        table->mSize = sead::Endian::swapU32(table->mSize);
    table->mCount = sead::Endian::swapU32(table->mCount);
    AudioMetaEntry* entries = table->mEntries;
    for (u32 i = 0; i < table->mCount; i++) {
        AudioMetaEntry& entry = entries[i];
        entry.mMetaData = sead::Endian::swapU32(entry.mMetaData);
        entry.mNameOffset = sead::Endian::swapU32(entry.mNameOffset);
        entry.mStartPos = sead::Endian::swapU32(entry.mStartPos);
        entry.mLength = sead::Endian::swapU32(entry.mLength);
    }
}

inline void swapParamTable(AudioMetaParamTable* table) {
    table->mSize = sead::Endian::swapU32(table->mSize);
    table->mCount = sead::Endian::swapU32(table->mCount);
    AudioMetaParam* params = table->mParams;
    for (u32 i = 0; i < table->mCount; i++) {
        AudioMetaParam& param = params[i];
        param.mId = sead::Endian::swapU32(param.mId);
        param.mValue = sead::Endian::swapU32(param.mValue);
    }
}

}  // namespace

// NON_MATCHING: the endian conversion is byte-for-byte the same; the only remaining gaps are the
// compiler's block ordering for the version dispatch, the address mode used for the record loops,
// and the resulting instruction scheduling and register allocation.
AudioMetaReader::AudioMetaReader(const void* data, const char*) {
    mData = nullptr;

    if (data == nullptr)
        return;

    const u8* bytes = static_cast<const u8*>(data);
    if (readTag(bytes) != cMagicAmta)
        return;

    const sead::Endian::Types endian =
        sead::Endian::markToEndian(*reinterpret_cast<const u16*>(bytes + 4));
    if (endian != sead::Endian::getHostEndian()) {
        u16* bom = reinterpret_cast<u16*>(const_cast<u8*>(bytes + 4));
        *bom = sead::Endian::swapU16(*bom);
        u16* version = reinterpret_cast<u16*>(const_cast<u8*>(bytes + 6));
        *version = sead::Endian::swapU16(*version);
    }

    const u16 version = *reinterpret_cast<const u16*>(bytes + 6);
    u8* base = const_cast<u8*>(bytes);

    if (version == 0x400) {
        mData = data;
        if (endian != sead::Endian::getHostEndian()) {
            AudioMetaHeader* header = reinterpret_cast<AudioMetaHeader*>(base);
            header->mFileSize = sead::Endian::swapU32(header->mFileSize);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);
            header->mStringTableOffset = sead::Endian::swapU32(header->mStringTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfoFields(info);
            info->mAmplitudePeak = sead::Endian::swapF32(info->mAmplitudePeak);
            for (u32 i = 0; i < 16; i++)
                info->mTrackData[i] = sead::Endian::swapU32(info->mTrackData[i]);

            swapEntryTable(getRecord<AudioMetaEntryTable>(base, header->mEntryTableOffset), true);
            swapParamTable(getRecord<AudioMetaParamTable>(base, header->mParamTableOffset));
        }
    } else if (version == 0x300) {
        mData = data;
        if (endian != sead::Endian::getHostEndian()) {
            AudioMetaHeader* header = reinterpret_cast<AudioMetaHeader*>(base);
            header->mFileSize = sead::Endian::swapU32(header->mFileSize);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);
            header->mStringTableOffset = sead::Endian::swapU32(header->mStringTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfoFields(info);
            for (u32 i = 0; i < 16; i++)
                info->mTrackData[i] = sead::Endian::swapU32(info->mTrackData[i]);

            swapEntryTable(getRecord<AudioMetaEntryTable>(base, header->mEntryTableOffset), true);
            swapParamTable(getRecord<AudioMetaParamTable>(base, header->mParamTableOffset));
        }
    } else if (version == 0x100) {
        mData = data;
        if (endian != sead::Endian::getHostEndian()) {
            AudioMetaHeader* header = reinterpret_cast<AudioMetaHeader*>(base);
            header->mFileSize = sead::Endian::swapU32(header->mFileSize);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfoFields(info);
            for (u32 i = 0; i < 16; i++)
                info->mTrackData[i] = sead::Endian::swapU32(info->mTrackData[i]);

            swapEntryTable(getRecord<AudioMetaEntryTable>(base, header->mEntryTableOffset), false);
        }
    }
}

f32 AudioMetaReader::getAmplitudePeakValue() const {
    const AudioMetaHeader* header = static_cast<const AudioMetaHeader*>(mData);
    if (header == nullptr)
        return 0.0f;
    if (header->mVersion != 0x400)
        return 1.0f;

    const AudioMetaInfo* info = getRecord<AudioMetaInfo>(header, header->mInfoOffset);
    return info->mAmplitudePeak;
}

const char* AudioMetaReader::getStringTable() const {
    const AudioMetaHeader* header = static_cast<const AudioMetaHeader*>(mData);
    if (header == nullptr)
        return nullptr;

    if (header->mVersion >= 0x300) {
        const u8* table = getRecord<u8>(header, header->mStringTableOffset);
        return reinterpret_cast<const char*>(table + 8);
    }
    if (header->mVersion == 0x100) {
        const u8* table = getRecord<u8>(header, header->mParamTableOffset);
        return reinterpret_cast<const char*>(table + 8);
    }
    return nullptr;
}

}  // namespace aal
