#include "aal/Emitter.h"

#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

#include "aal/ActiveSoundLimiter.h"
#include "aal/Arbiter.h"
#include "aal/Handle.h"
#include "aal/IAssetInfoReadable.h"
#include "aal/LimiterUtil.h"
#include "aal/SoundSource.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

s32 Emitter::getRequiredMemSize() {
    return LimiterUtil::getMaxActiveSoundLimiterSize() + 0x1e0;
}

Emitter::Emitter()
    : mInitialized(false), mDefaultParam(), mSoundSourceList(nullptr), mSoundSourceLock(),
      mActiveSoundLimiterBuffer(nullptr), mActiveSoundLimiter(nullptr), mSpatialSetting(),
      mDebugParam{}, mDebugFlags(0), mName(nullptr) {}

Emitter::~Emitter() {}

// NON_MATCHING: the stores that clear the sound source list's self pointers and element count are
// scheduled differently; the data written is identical.
bool Emitter::initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    if (mInitialized)
        return true;

    heap->getMaxAllocatableSize(8);
    mSoundSourceList = new (heap, std::nothrow) sead::OffsetList<SoundSource>();
    if (mSoundSourceList == nullptr)
        return false;
    mSoundSourceList->initOffset(0x1e0);

    heap->getMaxAllocatableSize(8);
    mActiveSoundLimiterBuffer =
        new (heap, std::nothrow) u8[LimiterUtil::getMaxActiveSoundLimiterSize()];
    if (mActiveSoundLimiterBuffer == nullptr) {
        delete mSoundSourceList;
        return false;
    }

    mSpatialSetting.reset();
    mInitialized = true;
    return true;
}

void Emitter::finalize() {
    if (!mInitialized)
        return;

    disconnectAllSoundSource_();
    SystemAccessor::getArbiter()->removeFromActiveEmitterList(this);

    mSoundSourceLock.lock();
    if (mSoundSourceList != nullptr) {
        delete mSoundSourceList;
        mSoundSourceList = nullptr;
    }
    mSoundSourceLock.unlock();

    if (mActiveSoundLimiterBuffer != nullptr) {
        delete[] mActiveSoundLimiterBuffer;
        mActiveSoundLimiterBuffer = nullptr;
    }

    if (mName != nullptr) {
        char* name = const_cast<char*>(mName->cstr());
        delete mName;
        mName = nullptr;
        delete[] name;
    }

    mInitialized = false;
}

void Emitter::disconnectAllSoundSource_() {
    mSoundSourceLock.lock();

    if (mSoundSourceList != nullptr) {
        auto end = mSoundSourceList->robustEnd();
        for (auto it = mSoundSourceList->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            source->execOnFinalizeEmitter();
            if (mSoundSourceList->indexOf(source) >= 0)
                mSoundSourceList->erase(source);
        }
    }

    mSoundSourceLock.unlock();
}

void Emitter::calc() {
    if (mActiveSoundLimiter == nullptr)
        return;

    mSoundSourceLock.lock();
    mActiveSoundLimiter->calcLimit(mSoundSourceList);
    mSoundSourceLock.unlock();
}

// NON_MATCHING: the setup result is kept in a register instead of being spilled, so the stack frame
// is smaller and the handle temporary sits at a different offset; the values produced are
// identical.
Handle Emitter::emit(const AssetInfo& info, SoundSource::SetupInfo* setupInfo,
                     StartResult* result) {
    if (!System::instance()->isEnabled()) {
        if (result != nullptr)
            *result = StartResult::NotInitialized;
        return Handle::cEmptyHandle;
    }

    if (!info.isValid())
        return Handle::cEmptyHandle;

    SoundSource* source = System::instance()->getArbiter()->allocSoundSource();
    if (source == nullptr) {
        if (result != nullptr)
            *result = StartResult::NoFreeSoundSource;
        return Handle::cEmptyHandle;
    }

    s32 setupResult = source->setup(info, setupInfo);
    if (setupResult >= 1) {
        System::instance()->getArbiter()->freeSoundSource(source);
        if (result != nullptr)
            *result = static_cast<StartResult>(setupResult);
        return Handle::cEmptyHandle;
    }

    source->mSpatialSetting.setPositioned(mSpatialSetting.isPositioned());
    source->mSpatialSetting.setPositionFollow(mSpatialSetting.isPositionFollow());
    if (mSpatialSetting.isPositioned())
        source->mSpatialSetting.setSpatialCalculatorSetting(
            mSpatialSetting.getSpatialCalculatorSetting());

    mSoundSourceLock.lock();
    if (mSoundSourceList != nullptr)
        mSoundSourceList->pushFront(source);
    source->mEmitter = this;
    SystemAccessor::getArbiter()->appendToActiveEmitterList(this);
    mSoundSourceLock.unlock();

    Handle handle;
    handle.attachSoundSource(source);
    if (result != nullptr)
        *result = StartResult::Success;
    return handle;
}

void Emitter::stop(f32 fade_out_time) {
    if (fade_out_time >= 0.0f) {
        if (mSoundSourceList != nullptr) {
            mSoundSourceLock.lock();
            auto end = mSoundSourceList->robustEnd();
            for (auto it = mSoundSourceList->robustBegin(); it != end; ++it)
                it->stop(fade_out_time, 0.0f);
            mSoundSourceLock.unlock();
        }
    }
}

bool Emitter::isActive() const {
    if (mSoundSourceList == nullptr)
        return false;

    for (auto it = mSoundSourceList->begin(); it != mSoundSourceList->end(); ++it) {
        if (it->isActive())
            return true;
    }
    return false;
}

void Emitter::removeSoundSource(SoundSource* source) {
    if (source == nullptr)
        return;

    mSoundSourceLock.lock();
    if (mSoundSourceList != nullptr && mSoundSourceList->indexOf(source) >= 0)
        mSoundSourceList->erase(source);
    mSoundSourceLock.unlock();

    if (!isActive())
        SystemAccessor::getArbiter()->removeFromActiveEmitterList(this);
}

#ifdef MATCHING_HACK_NX_CLANG
// The original keeps a frame around the readAssetInfo call; clang folds it into a sibling call.
__attribute__((disable_tail_calls))
#endif
// NON_MATCHING: the result normalisation is branchless instead of the original's conditional
// 0/1 returns; the returned value is identical.
bool Emitter::searchAssetInfo(AssetInfo* info, IAssetInfoReadable* reader,
                              const sead::SafeStringBase<char>& name, bool flag) {
    if (name.getStringTop()[0] == sead::SafeStringBase<char>::cNullChar)
        return false;

    if (reader == nullptr)
        return false;

    if (reader->readAssetInfo(info, name))
        return true;
    return false;
}

void Emitter::setDebugSolo(bool enabled) {
    if (enabled) {
        mDebugFlags |= DebugFlag_Solo;
        mDebugFlags &= ~DebugFlag_Mute;
    } else {
        mDebugFlags &= ~DebugFlag_Solo;
    }
}

// NON_MATCHING: the two conditional selects use the opposite condition code with swapped operands;
// the value written is identical.
void Emitter::setDebugMute(bool enabled) {
    mDebugFlags = (mDebugFlags & DebugFlag_Solo) == 0 ?
                      (enabled ? (mDebugFlags | DebugFlag_Mute) : (mDebugFlags & ~DebugFlag_Mute)) :
                      (mDebugFlags & ~DebugFlag_Mute);
}

bool Emitter::isDebugMuted() const {
    return false;
}

}  // namespace aal
