#pragma once

#include <aal/Handle.h>
#include <aal/ISpeakerBalanceSupplier.h>
#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// A sound source supplier that feeds aal's direct speaker balance.
class DirectSpeaker1Supplier : public aal::ISpeakerBalanceSupplier {
public:
    const aal::Handle& getHandle() const { return mHandle; }

    void calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                            int channelIndex, f32 volume) override;

private:
    aal::Handle mHandle;  // 0x08
    u32 _18;              // 0x18
};
KSYS_CHECK_SIZE_NX150(DirectSpeaker1Supplier, 0x20);

/// Fixed-size pool of direct speaker balance suppliers.
class DirectSpeaker1SupplierPool {
public:
    static constexpr s32 cNumSuppliers = 16;

    const DirectSpeaker1Supplier* getSuppliers() const { return mSuppliers; }

private:
    s32 mCount;  // 0x00
    // 0x04: padding
    DirectSpeaker1Supplier mSuppliers[cNumSuppliers];  // 0x08
};
KSYS_CHECK_SIZE_NX150(DirectSpeaker1SupplierPool, 0x208);

/// Updates the sound sources of the active suppliers in @p pool.
void scanDirectSpeaker1SupplierPool(DirectSpeaker1SupplierPool* pool);

}  // namespace ksys::snd
