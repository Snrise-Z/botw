#include "aal/UnifierSpeakerBalanceTable.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

#include "aal/Interior.h"
#include "aal/InteriorSet.h"
#include "aal/OutputDevice.h"
#include "aal/Settings.h"
#include "aal/SpeakerChannelVolume.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"
#include "aal/UnifierSpeakerBalanceData.h"

namespace aal {

namespace {

constexpr s32 cNumSpeakerChannels = 5;

// The table stores one balance per discrete angle section (a full circle is split into this many
// sections) and per spread level. The spread levels interpolate the interior's own spread up to a
// fully even spread.
constexpr s32 cNumAngleSections = 0x40;
constexpr s32 cNumSpreadLevels = 0x30;

// Element strides of the flat table. The table has no per-device stride because DeviceType::TV is
// the only device; the per-device pointer array selects the block.
constexpr s32 cInteriorDataStride = cNumSpreadLevels * cNumAngleSections;
constexpr s32 cSpreadLevelStride = cNumAngleSections;

// The default balance written for an interior whose layout is unknown: the two front speakers
// share the gain evenly and everything else is silent.
constexpr u8 cDefaultFrontVolume = 0xb4;

constexpr f32 cAngleIdxScale = 2147483648.0f;  // 2^31: half a circle (a full circle is 2^32)
constexpr f32 cSpreadLevelScale = 47.0f;       // the last spread level
constexpr f32 cVolumeScale = 255.0f;           // the byte scale of the balance table

/// Converts a gain to the 0..255 scale of the balance table, clamping out-of-range values.
u8 calcVolumeU8(f32 gain) {
    f32 value = gain * cVolumeScale;
    if (value < 0.0f)
        value = 0.0f;
    else if (value > cVolumeScale)
        value = cVolumeScale;

    return static_cast<u8>(static_cast<s32>(value));
}

}  // namespace

UnifierSpeakerBalanceTable::UnifierSpeakerBalanceTable() : mTable(nullptr) {}

UnifierSpeakerBalanceTable::~UnifierSpeakerBalanceTable() {
    if (mTable != nullptr) {
        if (mTable[DeviceType::TV] != nullptr) {
            delete[] mTable[DeviceType::TV];
            mTable[DeviceType::TV] = nullptr;
        }
        delete[] mTable;
        mTable = nullptr;
    }

    if (mTotalVolumeMax[DeviceType::TV] != nullptr) {
        delete[] mTotalVolumeMax[DeviceType::TV];
        mTotalVolumeMax[DeviceType::TV] = nullptr;
    }
}

// NON_MATCHING: the allocations, the zero fill and the call to makeTable() are identical, but
// the compiler folds the element-count scaling into the index arithmetic and schedules the
// independent member stores differently.
void UnifierSpeakerBalanceTable::initialize(sead::Heap* heap) {
    mTable = new (heap, 8) UnifierSpeakerBalanceData*[DeviceType::size()];

    Settings* settings = SystemAccessor::getSettings();
    s32 numInteriorMax = 1;
    if (settings->mOutputDevice != nullptr)
        numInteriorMax = settings->mOutputDevice->getNumOfInteriorMax();

    mTable[DeviceType::TV] =
        new (heap, 8) UnifierSpeakerBalanceData[numInteriorMax * cInteriorDataStride]();
    mTotalVolumeMax[DeviceType::TV] = new (heap, 8) f32[numInteriorMax];
    mNumInterior = numInteriorMax;

    makeTable();
}

void UnifierSpeakerBalanceTable::fillDefault_(UnifierSpeakerBalanceData* data) const {
    for (s32 angle = 0; angle < cNumAngleSections; angle++) {
        for (s32 level = 0; level < cNumSpreadLevels; level++) {
            UnifierSpeakerBalanceData& entry = data[level * cSpreadLevelStride + angle];
            entry.mVolume[0] = cDefaultFrontVolume;
            entry.mVolume[1] = cDefaultFrontVolume;
            entry.mVolume[2] = 0;
            entry.mVolume[3] = 0;
            entry.mVolume[4] = 0;
        }
    }
}

// NON_MATCHING: every angle section and spread level is filled with the same balance calls in
// the same order, but the compiler keeps the table strides in element units instead of byte units
// and folds part of the index scaling, so a few address-arithmetic instructions and the frame
// differ.
void UnifierSpeakerBalanceTable::makeTable() {
    Settings* settings = System::instance()->getSettings();
    InteriorSet* interiorSet = settings->mOutputDevice->mInteriorSet;
    UnifierSpeakerBalanceData* const data = mTable[DeviceType::TV];

    if (interiorSet == nullptr) {
        for (s32 i = 0; i < mNumInterior; i++)
            fillDefault_(data + i * cInteriorDataStride);

        mNumInteriorReady = 0;
        return;
    }

    const SpeakerBalanceMode mode = settings->getCurrentSpeakerBalanceMode(DeviceType::TV);
    const s32 numReady = sead::Mathi::min(mNumInterior, interiorSet->getNumOfInterior());
    mNumInteriorReady = numReady;
    if (numReady < 1)
        return;

    for (s32 i = 0; i < numReady; i++) {
        Interior* interior = interiorSet->getInterior(i);
        if (interior == nullptr) {
            fillDefault_(data + i * cInteriorDataStride);
            continue;
        }

        const f32 interiorSpread = interior->mSpread;
        f32 totalVolumeMax = 0.0f;

        for (s32 angle = 0; angle < cNumAngleSections; angle++) {
            const u32 angleIdx = 0x2000000 | static_cast<u32>(angle << 26);
            UnifierSpeakerBalanceData* const balance = data + i * cInteriorDataStride + angle;

            if (interior->hasRear()) {
                const u32 baseAngle = angleIdx - interior->mFrontSpeakerAngleIdx;
                if (interiorSpread == 0.0f)
                    calcSpeakerBalance_(balance, *interior, baseAngle, mode);
                else
                    calcSpeakerBalanceSpread_(balance, *interior, baseAngle, interiorSpread, mode);

                for (s32 level = 1; level < cNumSpreadLevels; level++) {
                    const f32 spread =
                        interiorSpread +
                        (1.0f - interiorSpread) * (static_cast<f32>(level) / cSpreadLevelScale);
                    calcSpeakerBalanceSpread_(data + i * cInteriorDataStride +
                                                  level * cSpreadLevelStride + angle,
                                              *interior, baseAngle, spread, mode);
                }
            } else {
                const u32 baseAngle = angleIdx + 0xc0000000;
                if (interiorSpread == 0.0f)
                    calcSpeakerBalanceStereo_(balance, baseAngle, mode);
                else
                    calcSpeakerBalanceSpreadStereo_(balance, baseAngle, interiorSpread, mode);

                for (s32 level = 1; level < cNumSpreadLevels; level++) {
                    const f32 spread =
                        interiorSpread +
                        (1.0f - interiorSpread) * (static_cast<f32>(level) / cSpreadLevelScale);
                    calcSpeakerBalanceSpreadStereo_(data + i * cInteriorDataStride +
                                                        level * cSpreadLevelStride + angle,
                                                    baseAngle, spread, mode);
                }
            }

            const UnifierSpeakerBalanceData& full =
                data[i * cInteriorDataStride + (cNumSpreadLevels - 1) * cSpreadLevelStride + angle];
            f32 sum = 0.0f;
            for (s32 channel = 0; channel < cNumSpeakerChannels; channel++)
                sum += static_cast<f32>(full.mVolume[channel]) / cVolumeScale;
            totalVolumeMax = sead::Mathf::max(totalVolumeMax, sum);
        }

        mTotalVolumeMax[DeviceType::TV][i] = totalVolumeMax;
    }
}

// NON_MATCHING: the same entry is read and converted; the compiler multiplies the combined
// element index by the element size instead of scaling the interior and angle parts separately,
// so only the address arithmetic differs.
void UnifierSpeakerBalanceTable::getSpeakerBalanceU8Range(SpeakerChannelVolume* out, s32 angleIndex,
                                                          DeviceType device, s32 interior) const {
    const UnifierSpeakerBalanceData* const data = mTable[device];
    const s32 angle = static_cast<u32>(angleIndex) < cNumAngleSections ? angleIndex : 0;
    const UnifierSpeakerBalanceData& entry = data[interior * cInteriorDataStride + angle];
    for (s32 i = 0; i < cNumSpeakerChannels; i++)
        out->mVolume[i] = static_cast<f32>(entry.mVolume[i]);
}

// NON_MATCHING: the same level is selected and the same entry is read; only the address
// arithmetic (combined element index vs. separately scaled parts) differs.
void UnifierSpeakerBalanceTable::getSpeakerBalanceU8RangeWithSpread(SpeakerChannelVolume* out,
                                                                    s32 angleIndex,
                                                                    DeviceType device, s32 interior,
                                                                    f32 spread) const {
    const UnifierSpeakerBalanceData* const data = mTable[device];
    const s32 level = static_cast<s32>(spread * cSpreadLevelScale);
    const s32 levelIndex = static_cast<u32>(level) < cNumSpreadLevels ? level : 0;
    const s32 angle = static_cast<u32>(angleIndex) < cNumAngleSections ? angleIndex : 0;
    const UnifierSpeakerBalanceData& entry =
        data[interior * cInteriorDataStride + levelIndex * cSpreadLevelStride + angle];
    for (s32 i = 0; i < cNumSpeakerChannels; i++)
        out->mVolume[i] = static_cast<f32>(entry.mVolume[i]);
}

f32 UnifierSpeakerBalanceTable::getTotalVolumeMax(DeviceType device, s32 interior) const {
    return mTotalVolumeMax[device][interior];
}

// NON_MATCHING: same overlap tests, same width and ratio expressions and same contributions for
// both destination sections; only register allocation and the order of a few float additions
// differ.
void UnifierSpeakerBalanceTable::calcSpread_(f32* p0, f32* p1, const AngleSection& src,
                                             const AngleSection* dsts, f32 step,
                                             SpeakerBalanceMode mode) const {
    if (mode == SpeakerBalanceMode::Disabled) {
        const AngleSection& first = dsts[0];
        if (first.mStart <= first.mEnd && src.mStart <= first.mEnd && first.mStart <= src.mEnd) {
            const u32 low = sead::Mathu::max(first.mStart, src.mStart);
            const u32 high = sead::Mathu::min(first.mEnd, src.mEnd);
            const f32 width = static_cast<f32>((1 - low) + high) / step;
            const f32 ratio =
                (static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart)) /
                (static_cast<f32>(src.mEnd - high) + static_cast<f32>((1 - low) + src.mEnd) +
                 static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart));
            *p0 = width * (1.0f - ratio) + *p0;
            *p1 = width * ratio + *p1;
        }

        const AngleSection& second = dsts[1];
        if (second.mEnd < second.mStart || second.mEnd < src.mStart || src.mEnd < second.mStart)
            return;

        const u32 low = sead::Mathu::max(second.mStart, src.mStart);
        const u32 high = sead::Mathu::min(second.mEnd, src.mEnd);
        const f32 width = static_cast<f32>((1 - low) + high) / step;
        const f32 ratio =
            (static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart)) /
            (static_cast<f32>(src.mEnd - high) + static_cast<f32>((1 - low) + src.mEnd) +
             static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart));
        *p0 = width * (1.0f - ratio) + *p0;
        *p1 = width * ratio + *p1;
    } else {
        const AngleSection& first = dsts[0];
        if (first.mStart <= first.mEnd && src.mStart <= first.mEnd && first.mStart <= src.mEnd) {
            const u32 low = sead::Mathu::max(first.mStart, src.mStart);
            const u32 high = sead::Mathu::min(first.mEnd, src.mEnd);
            const f32 width = static_cast<f32>((1 - low) + high) / step;
            const f32 ratio =
                (static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart)) /
                (static_cast<f32>(src.mEnd - high) + static_cast<f32>((1 - low) + src.mEnd) +
                 static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart));
            f32 sin_value;
            f32 cos_value;
            sead::Mathf::sinCosIdx(&sin_value, &cos_value, static_cast<u32>(ratio * 1073741824.0f));
            *p0 = *p0 + width * cos_value;
            *p1 = width * sin_value + *p1;
        }

        const AngleSection& second = dsts[1];
        if (second.mEnd < second.mStart || second.mEnd < src.mStart || src.mEnd < second.mStart)
            return;

        const u32 low = sead::Mathu::max(second.mStart, src.mStart);
        const u32 high = sead::Mathu::min(second.mEnd, src.mEnd);
        const f32 width = static_cast<f32>((1 - low) + high) / step;
        const f32 ratio =
            (static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart)) /
            (static_cast<f32>(src.mEnd - high) + static_cast<f32>((1 - low) + src.mEnd) +
             static_cast<f32>(low - src.mStart) + static_cast<f32>((high + 1) - src.mStart));
        f32 sin_value;
        f32 cos_value;
        sead::Mathf::sinCosIdx(&sin_value, &cos_value, static_cast<u32>(ratio * 1073741824.0f));
        *p0 = *p0 + width * cos_value;
        *p1 = width * sin_value + *p1;
    }
}

// NON_MATCHING: same channel selection, same angle indices, same ratio and same converted values;
// only register allocation and instruction scheduling differ.
void UnifierSpeakerBalanceTable::calcSpeakerBalance_(UnifierSpeakerBalanceData* out,
                                                     const Interior& interior, u32 angle,
                                                     SpeakerBalanceMode mode) {
    f32 volumes[cNumSpeakerChannels] = {};
    const s32 numChannels = interior.hasCenter() ? 5 : 4;

    s32 channel = 0;
    u32 start = 0;
    u32 end = 0;
    for (; channel < numChannels; channel++) {
        s32 index = channel;
        asm("" : "+m"(index));
        start = interior.mSpeakerAngleIdx[static_cast<u32>(index) < 5 ? index : 0];

        index = channel + 1;
        asm("" : "+m"(index));
        end = channel < (interior.hasCenter() ? 4 : 3) ?
                  interior.mSpeakerAngleIdx[static_cast<u32>(index) < 5 ? index : 0] - 1 :
                  0xffffffff;
        if (start <= angle && angle <= end)
            break;
    }

    if (channel < numChannels) {
        const f32 ratio = static_cast<f32>(angle - start) / static_cast<f32>((1 - start) + end);

        f32 sin_value;
        f32 cos_value;
        if (mode == SpeakerBalanceMode::Disabled) {
            cos_value = sead::Mathf::sqrt(1.0f - ratio);
            sin_value = sead::Mathf::sqrt(ratio);
        } else {
            sead::Mathf::sinCosIdx(&sin_value, &cos_value, static_cast<u32>(ratio * 1073741824.0f));
        }

        volumes[channel] = cos_value;
        volumes[channel < numChannels - 1 ? channel + 1 : 0] = sin_value;
    }

    const f32 rearGain = interior.mRearSpeakerGain;
    out->mVolume[4] = calcVolumeU8(volumes[4]);
    out->mVolume[1] = calcVolumeU8(volumes[0]);
    out->mVolume[3] = calcVolumeU8(rearGain * volumes[1]);
    out->mVolume[2] = calcVolumeU8(rearGain * volumes[2]);
    out->mVolume[0] = calcVolumeU8(volumes[3]);
}

// NON_MATCHING: the same spread window (including its split on angular wrap), the same channel
// sections with the same per-channel hasCenter() bounds check and the same converted values; only
// register allocation and instruction scheduling differ.
void UnifierSpeakerBalanceTable::calcSpeakerBalanceSpread_(UnifierSpeakerBalanceData* out,
                                                           const Interior& interior, u32 angle,
                                                           f32 spread, SpeakerBalanceMode mode) {
    f32 volumes[cNumSpeakerChannels] = {};

    u32 halfSpread = static_cast<u32>(spread * cAngleIdxScale);
    if (halfSpread == 0)
        halfSpread = 1;

    // The spread window may wrap around the end of the circle; in that case it is split into a
    // section at the start of the circle and one at the end.
    AngleSection dsts[2] = {{0xffffffff, 0xffffffff}, {0xffffffff, 0xffffffff}};
    const u32 startAngle = angle - halfSpread;
    const u32 endAngle = angle + halfSpread - 1;
    if (startAngle <= endAngle) {
        dsts[0].mStart = startAngle;
        dsts[0].mEnd = endAngle;
    } else {
        dsts[0].mStart = 0;
        dsts[0].mEnd = endAngle;
        dsts[1].mStart = startAngle;
        dsts[1].mEnd = 0xffffffff;
    }

    const s32 numChannels = interior.hasCenter() ? 5 : 4;
    const f32 step = static_cast<f32>(halfSpread) + static_cast<f32>(halfSpread);
    for (s32 i = 0; i < numChannels; i++) {
        s32 index = i;
        asm("" : "+m"(index));
        const u32 start = interior.mSpeakerAngleIdx[static_cast<u32>(index) < 5 ? index : 0];

        index = i + 1;
        asm("" : "+m"(index));
        const u32 end = i < (interior.hasCenter() ? 4 : 3) ?
                            interior.mSpeakerAngleIdx[static_cast<u32>(index) < 5 ? index : 0] - 1 :
                            0xffffffff;
        const AngleSection src = {start, end};
        f32* const next = i < numChannels - 1 ? &volumes[i + 1] : &volumes[0];
        calcSpread_(&volumes[i], next, src, dsts, step, mode);
    }

    if (mode == SpeakerBalanceMode::Disabled) {
        for (s32 i = 0; i < numChannels; i++)
            volumes[i] = sead::Mathf::sqrt(volumes[i]);
    }

    const f32 rearGain = interior.mRearSpeakerGain;
    out->mVolume[4] = calcVolumeU8(volumes[4]);
    out->mVolume[1] = calcVolumeU8(volumes[0]);
    out->mVolume[3] = calcVolumeU8(rearGain * volumes[1]);
    out->mVolume[2] = calcVolumeU8(rearGain * volumes[2]);
    out->mVolume[0] = calcVolumeU8(volumes[3]);
}

// NON_MATCHING: the same wrap-split spread window and the same two half-circle sections are
// distributed and converted identically; only register allocation and instruction scheduling
// differ.
void UnifierSpeakerBalanceTable::calcSpeakerBalanceSpreadStereo_(UnifierSpeakerBalanceData* out,
                                                                 u32 angle, f32 spread,
                                                                 SpeakerBalanceMode mode) {
    f32 volumes[cNumSpeakerChannels] = {};

    u32 halfSpread = static_cast<u32>(spread * cAngleIdxScale);
    if (halfSpread == 0)
        halfSpread = 1;

    AngleSection dsts[2] = {{0xffffffff, 0xffffffff}, {0xffffffff, 0xffffffff}};
    const u32 startAngle = angle - halfSpread;
    const u32 endAngle = angle + halfSpread - 1;
    if (startAngle <= endAngle) {
        dsts[0].mStart = startAngle;
        dsts[0].mEnd = endAngle;
    } else {
        dsts[0].mStart = 0;
        dsts[0].mEnd = endAngle;
        dsts[1].mStart = startAngle;
        dsts[1].mEnd = 0xffffffff;
    }

    const f32 step = static_cast<f32>(halfSpread) + static_cast<f32>(halfSpread);
    AngleSection src;
    src.mStart = 0;
    src.mEnd = 0x7fffffff;
    calcSpread_(&volumes[0], &volumes[3], src, dsts, step, mode);
    src.mStart = 0x80000000;
    src.mEnd = 0xffffffff;
    calcSpread_(&volumes[3], &volumes[0], src, dsts, step, mode);

    if (mode == SpeakerBalanceMode::Disabled) {
        volumes[0] = sead::Mathf::sqrt(volumes[0]);
        volumes[1] = sead::Mathf::sqrt(volumes[1]);
    }

    out->mVolume[1] = calcVolumeU8(volumes[0]);
    out->mVolume[0] = calcVolumeU8(volumes[3]);
    out->mVolume[4] = 0;
    out->mVolume[2] = 0;
    out->mVolume[3] = 0;
}

// NON_MATCHING: same ratio, same values and same channel write order; only the instruction
// schedule differs.
void UnifierSpeakerBalanceTable::calcSpeakerBalanceStereo_(UnifierSpeakerBalanceData* out,
                                                           u32 angle, SpeakerBalanceMode mode) {
    f32 volumes[cNumSpeakerChannels] = {};

    s32 cosChannel = 0;
    s32 sinChannel = 3;
    u32 baseAngle = 0;
    if (static_cast<s32>(angle) < 0) {
        cosChannel = 3;
        sinChannel = 0;
        baseAngle = 0x80000000;
    }

    const f32 ratio = static_cast<f32>(angle - baseAngle) * 4.656612873077393e-10f;

    f32 sin_value;
    f32 cos_value;
    if (mode == SpeakerBalanceMode::Disabled) {
        cos_value = sead::Mathf::sqrt(1.0f - ratio);
        sin_value = sead::Mathf::sqrt(ratio);
    } else {
        sead::Mathf::sinCosIdx(&sin_value, &cos_value, static_cast<u32>(ratio * 1073741824.0f));
    }

    volumes[cosChannel] = cos_value;
    volumes[sinChannel] = sin_value;

    out->mVolume[1] = calcVolumeU8(volumes[0]);
    out->mVolume[0] = calcVolumeU8(volumes[3]);
    out->mVolume[4] = 0;
    out->mVolume[2] = 0;
    out->mVolume[3] = 0;
}

}  // namespace aal
