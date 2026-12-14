#include "aal/ActiveSoundLimiter.h"

#include "aal/SoundSource.h"

namespace aal {

ActiveSoundLimiter::ActiveSoundLimiter()
    : mLimit(-1), mStopInsteadOfVirtualize(0), mIgnoreStopOrVirtual(0), mVirtualizedBy(1),
      mIgnoreUnified(false), _15(false), mCheckVirtualized(false) {}

void ActiveSoundLimiter::setup(const Settings& settings) {
    // The two adjacent flags are copied together as a pair.
    *reinterpret_cast<u16*>(&mStopInsteadOfVirtualize) =
        *reinterpret_cast<const u16*>(&settings.mStopInsteadOfVirtualize);
    mLimit = settings.mLimit;
}

// NON_MATCHING: register allocation and instruction scheduling differ; the emitted function has
// the same size and applies the same limit.
void ActiveSoundLimiter::calcLimit(sead::OffsetList<SoundSource>* list) {
    if (mLimit < 0) {
        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            if (mCheckVirtualized)
                source->isVirtualized(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy));
            source->unvirtualize(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy));
        }
        return;
    }

    if (mLimit == 0) {
        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            if (source->mSpatialSetting.isUnified())
                continue;
            if (!source->canVirtualize())
                continue;

            if (mStopInsteadOfVirtualize) {
                source->stop(0.0f, 0.0f);
            } else {
                source->virtualize(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy),
                                   static_cast<DebuggerResult>(0x20000));
            }
        }
        return;
    }

    sortSoundSourceList_(list);

    s32 count = 0;
    const auto end = list->robustEnd();
    for (auto it = list->robustBegin(); it != end; ++it) {
        SoundSource* source = &*it;
        if (source->mSpatialSetting.isUnified())
            continue;
        if (mIgnoreUnified && source->mSpeakerBalanceSupplier != nullptr)
            continue;

        if (count < mLimit) {
            if (mCheckVirtualized)
                source->isVirtualized(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy));
            source->unvirtualize(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy));
        } else {
            const u32 result = getDebuggerResultWhenLimit_();
            if (source->canVirtualize()) {
                if (mStopInsteadOfVirtualize) {
                    source->stop(0.0f, 0.0f);
                } else {
                    source->virtualize(static_cast<SoundSource::VirtualizedBy>(mVirtualizedBy),
                                       static_cast<DebuggerResult>(result));
                }
            }
        }

        ++count;
    }
}

}  // namespace aal
