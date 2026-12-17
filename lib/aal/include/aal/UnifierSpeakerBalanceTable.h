#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"
#include "aal/SpeakerBalanceMode.h"

namespace sead {
class Heap;
}

namespace aal {

class Interior;
class SpeakerChannelVolume;
class UnifierSpeakerBalanceData;

/// Look-up table of precomputed speaker balances for the unified sound sources, sampled by
/// angle section, output device, interior and spread.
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

    /// An angular range of the balance table, measured in the fixed-point angle units used by the
    /// audio system (a full circle is 2^32).
    struct AngleSection {
        u32 mStart;  // 0x00
        u32 mEnd;    // 0x04
    };

    void calcSpeakerBalanceSpread_(UnifierSpeakerBalanceData* out, const Interior& interior,
                                   u32 angle, f32 spread, SpeakerBalanceMode mode);
    void calcSpeakerBalance_(UnifierSpeakerBalanceData* out, const Interior& interior, u32 angle,
                             SpeakerBalanceMode mode);
    void calcSpeakerBalanceSpreadStereo_(UnifierSpeakerBalanceData* out, u32 angle, f32 spread,
                                         SpeakerBalanceMode mode);
    void calcSpeakerBalanceStereo_(UnifierSpeakerBalanceData* out, u32 angle,
                                   SpeakerBalanceMode mode);
    void calcSpread_(f32* p0, f32* p1, const AngleSection& src, const AngleSection* dsts, f32 step,
                     SpeakerBalanceMode mode) const;

    void fillDefault_(UnifierSpeakerBalanceData* data) const;

    UnifierSpeakerBalanceData** mTable;        // 0x00
    f32* mTotalVolumeMax[DeviceType::size()];  // 0x08
    s32 mNumInterior;                          // 0x10
    s32 mNumInteriorReady;                     // 0x14
};
KSYS_CHECK_SIZE_NX150(UnifierSpeakerBalanceTable, 0x18);

}  // namespace aal
