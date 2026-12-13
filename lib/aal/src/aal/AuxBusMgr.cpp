#include "aal/AuxBusMgr.h"

namespace aal {

/// Default value copied into the manager. The original reads it with a real load (it is not a
/// constant there); `volatile` keeps the load instead of constant-folding it away.
static volatile u64 sDefaultValue = 0;

AuxBusMgr::AuxBusMgr()
    : _28(0), _30(0), mChannelNum(160), mSampleRate(32000.0f), _40(1), mEnvFxSendFader(1.0f),
      mEnvFxReturnFader(1.0f), mEnvFxSend(0.0f), mEnvFxReturn(0.0f) {
    _80 = 0;
    mDefaultValue.value = sDefaultValue;
    mEnvFxSendFader.moveTo(0.0f, 0.0f);
    mEnvFxReturnFader.moveTo(0.0f, 0.0f);
}

SEAD_SINGLETON_DISPOSER_IMPL(AuxBusMgr)

}  // namespace aal
