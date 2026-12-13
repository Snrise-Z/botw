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

inline void swapInfo0420(AudioMetaInfo* info) {
    info->_04 = sead::Endian::swapU32(info->_04);
    info->_14 = sead::Endian::swapU32(info->_14);
    info->_18 = sead::Endian::swapU32(info->_18);
    info->_1c = sead::Endian::swapU32(info->_1c);
    info->_20 = sead::Endian::swapU32(info->_20);
}

inline void swapEntryTable(AudioMetaEntryTable* table, bool swapHead) {
    if (swapHead)
        table->_04 = sead::Endian::swapU32(table->_04);
    table->mCount = sead::Endian::swapU32(table->mCount);
    AudioMetaEntry* entries = table->mEntries;
    for (u32 i = 0; i < table->mCount; i++) {
        AudioMetaEntry& entry = entries[i];
        entry._00 = sead::Endian::swapU32(entry._00);
        entry._04 = sead::Endian::swapU32(entry._04);
        entry._08 = sead::Endian::swapU32(entry._08);
        entry._0c = sead::Endian::swapU32(entry._0c);
    }
}

inline void swapParamTable(AudioMetaParamTable* table) {
    table->_04 = sead::Endian::swapU32(table->_04);
    table->mCount = sead::Endian::swapU32(table->mCount);
    AudioMetaParam* params = table->mParams;
    for (u32 i = 0; i < table->mCount; i++) {
        AudioMetaParam& param = params[i];
        param._00 = sead::Endian::swapU32(param._00);
        param._04 = sead::Endian::swapU32(param._04);
    }
}

}  // namespace

// NON_MATCHING: the endian conversion is identical; the compiler arranged the version dispatch and
// the record loops differently (different block ordering and address mode for the loop base), which
// also changes instruction scheduling and register allocation.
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
            header->_08 = sead::Endian::swapU32(header->_08);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);
            header->mStringTableOffset = sead::Endian::swapU32(header->mStringTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfo0420(info);
            info->mAmplitudePeak = sead::Endian::swapF32(info->mAmplitudePeak);
            for (u32 i = 0; i < 16; i++)
                info->_28[i] = sead::Endian::swapU32(info->_28[i]);

            swapEntryTable(getRecord<AudioMetaEntryTable>(base, header->mEntryTableOffset), true);
            swapParamTable(getRecord<AudioMetaParamTable>(base, header->mParamTableOffset));
        }
    } else if (version == 0x300) {
        mData = data;
        if (endian != sead::Endian::getHostEndian()) {
            AudioMetaHeader* header = reinterpret_cast<AudioMetaHeader*>(base);
            header->_08 = sead::Endian::swapU32(header->_08);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);
            header->mStringTableOffset = sead::Endian::swapU32(header->mStringTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfo0420(info);
            for (u32 i = 0; i < 16; i++)
                info->_28[i] = sead::Endian::swapU32(info->_28[i]);
            info->mAmplitudePeak = sead::Endian::swapF32(info->mAmplitudePeak);

            swapEntryTable(getRecord<AudioMetaEntryTable>(base, header->mEntryTableOffset), true);
            swapParamTable(getRecord<AudioMetaParamTable>(base, header->mParamTableOffset));
        }
    } else if (version == 0x100) {
        mData = data;
        if (endian != sead::Endian::getHostEndian()) {
            AudioMetaHeader* header = reinterpret_cast<AudioMetaHeader*>(base);
            header->_08 = sead::Endian::swapU32(header->_08);
            header->mInfoOffset = sead::Endian::swapU32(header->mInfoOffset);
            header->mEntryTableOffset = sead::Endian::swapU32(header->mEntryTableOffset);
            header->mParamTableOffset = sead::Endian::swapU32(header->mParamTableOffset);

            AudioMetaInfo* info = getRecord<AudioMetaInfo>(base, header->mInfoOffset);
            swapInfo0420(info);
            for (u32 i = 0; i < 16; i++)
                info->_28[i] = sead::Endian::swapU32(info->_28[i]);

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
