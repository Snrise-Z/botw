#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace aal {

class SpeakerChannelVolume;
enum class DeviceType : s32;

/// Interface implemented by objects that supply the speaker balance for a sound source.
class ISpeakerBalanceSupplier {
    SEAD_RTTI_BASE(ISpeakerBalanceSupplier)

public:
    virtual ~ISpeakerBalanceSupplier() = default;

    /// Writes the balance of a single output channel to @p out.
    virtual void calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device, int channelIndex,
                                    f32 volume) = 0;

    /// Selects the output channel from @p channelIndex and forwards to the single-channel overload.
    virtual void calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device, int numChannels,
                                    int channelIndex, f32 volume);

    virtual f32 getEnvFxReduction() const { return -1.0f; }
    virtual f32 getFilterReduction() const { return 0.0f; }
    virtual f32 getPriorityReduction() const { return 1.0f; }
    virtual f32 getLpf() const { return 0.0f; }
    virtual f32 getReductionVolumeMax(int channel) const { return 1.0f; }
};

}  // namespace aal
