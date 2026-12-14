#include "aal/SDKFoundation.h"

namespace aal {

SDKFoundation::InitializeArg::InitializeArg()
    : mNumChannels(4), mSoundHeapSize(0x4000), mStreamHeapSize(0x20000), mHeapMode(3),
      mConeHeapSize(0x4000), mMemorySizeRate(1.0f), mHeapSize(0), mNumSoundSource(5), _40(0),
      _48(0), _50(0), mSoundPlayerCount(1), mSampleRate(32000), mWorkerCount(0x60),
      mStreamReadCacheSize(0x20000) {}

}  // namespace aal
