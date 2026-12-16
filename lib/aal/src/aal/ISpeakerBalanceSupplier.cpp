#include "aal/ISpeakerBalanceSupplier.h"

#include "aal/DeviceType.h"
#include "aal/SpeakerChannelVolume.h"

namespace aal {

void ISpeakerBalanceSupplier::calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device,
                                                 int numChannels, int channelIndex, f32 volume) {
    calcSpeakerBalance(out, device, channelIndex, volume);
}

}  // namespace aal
