#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"

namespace sead {
class Heap;
}

namespace aal {

class SpeakerChannelVolume;

/// Look-up table of precomputed speaker balances for the unified sound sources.
class UnifierSpeakerBalanceTable {
public:
    UnifierSpeakerBalanceTable();
    ~UnifierSpeakerBalanceTable();

    void initialize(sead::Heap* heap);
    void makeTable();

    /// Writes the table's balance for the given angle section, device and interior to @a out.
    void getSpeakerBalanceU8Range(SpeakerChannelVolume* out, s32 angleIndex, DeviceType device,
                                  s32 interior) const;
    /// Same as getSpeakerBalanceU8Range() but blends in @a spread.
    void getSpeakerBalanceU8RangeWithSpread(SpeakerChannelVolume* out, s32 angleIndex,
                                            DeviceType device, s32 interior, f32 spread) const;

    /// Returns the maximum total volume for the given device and interior.
    f32 getTotalVolumeMax(DeviceType device, s32 interior) const;

private:
    friend class SpeakerBalanceUnifierArea;

    void* mTable;           // 0x00
    void* mData;            // 0x08
    s32 mNumInterior;       // 0x10
    s32 mNumInteriorReady;  // 0x14
};
KSYS_CHECK_SIZE_NX150(UnifierSpeakerBalanceTable, 0x18);

}  // namespace aal
