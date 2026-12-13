#include "aal/Arbiter.h"

#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "aal/Emitter.h"
#include "aal/GroupMgr.h"
#include "aal/SoundSource.h"
#include "aal/SoundSourceUnifier.h"
#include "aal/SpatialCalculatorPool.h"
#include "aal/SpatialPlayingParamPool.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

// The two globals below are not named in the symbol table; they belong to the sound debug
// subsystem. The first requests a one-shot reset of the second by the audio arbiter.
extern bool gSoundDebugResetRequest;
extern u32 gSoundDebugResetValue;

// NON_MATCHING: the two adjacent distance constants are stored with separate 32-bit moves instead
// of one 64-bit move, and the constant stores are scheduled slightly differently. Data is
// identical.
Arbiter::Arbiter()
    : mCalcCount(0), mEmitterHeap(nullptr), mSoundSourceIdCounter(1), mSoundSourceSearchHint(0),
      mSpatialCalculatorPool(nullptr), mSpatialPlayingParamPool(nullptr),
      mEmitterAllocateCallback(nullptr), mWorkBuffer(nullptr), mEmitterCount(0), _14c(0), _150(0),
      mDebugFlags(0), mMinDistance(40.0f), mMaxDistance(50.0f), mTextBuffer(nullptr),
      mDebugSoloName(nullptr), mDebugMuteName(nullptr), mDebugFilterName(nullptr), _180(false),
      _188(0), _190(0), _194(false) {}

Arbiter::~Arbiter() {
    finalize();
}

void Arbiter::initialize(const InitializeArg& arg, sead::Heap* heap) {
    mSoundSourceArray.allocBuffer(arg.numSoundSource, heap, 8);

    for (s32 i = 0; i < arg.numSoundSource; i++) {
        SoundSource* source = new (heap, 8) SoundSource();
        source->initialize(heap);
        mSoundSourceArray.pushBack(source);
    }

    mSpatialCalculatorPool = new (heap, 8) SpatialCalculatorPool();
    if (mSpatialCalculatorPool != nullptr)
        mSpatialCalculatorPool->initialize(arg.numSpatialCalculator, heap,
                                           arg.spatialCalculatorFactory);

    mSpatialPlayingParamPool = new (heap, 8) SpatialPlayingParamPool();
    if (mSpatialPlayingParamPool != nullptr)
        mSpatialPlayingParamPool->initialize(arg.numSpatialPlayingParam, heap);

    mActiveEmitterList.initOffset(0x128);
    mActiveSoundSourceList.initOffset(0x1c0);
    mSoundSourceIdCounter = 1;
    mSoundSourceSearchHint = 0;
}

void Arbiter::finalize() {
    mActiveEmitterList.clear();
    mActiveSoundSourceList.clear();

    if (mSoundSourceArray.isBufferReady()) {
        for (s32 i = 0; i < mSoundSourceArray.size(); i++) {
            mSoundSourceArray[i]->finalize();
            delete mSoundSourceArray[i];
        }
        mSoundSourceArray.freeBuffer();
    }

    if (mSpatialCalculatorPool != nullptr) {
        mSpatialCalculatorPool->finalize();
        delete mSpatialCalculatorPool;
        mSpatialCalculatorPool = nullptr;
    }

    if (mSpatialPlayingParamPool != nullptr) {
        mSpatialPlayingParamPool->finalize();
        delete mSpatialPlayingParamPool;
        mSpatialPlayingParamPool = nullptr;
    }

    if (mWorkBuffer != nullptr) {
        delete[] mWorkBuffer;
        mWorkBuffer = nullptr;
    }

    if (mTextBuffer != nullptr) {
        delete mTextBuffer;
        mTextBuffer = nullptr;
    }

    if (mDebugSoloName != nullptr) {
        delete mDebugSoloName;
        mDebugSoloName = nullptr;
    }

    if (mDebugMuteName != nullptr) {
        delete mDebugMuteName;
        mDebugMuteName = nullptr;
    }

    if (mDebugFilterName != nullptr) {
        delete mDebugFilterName;
        mDebugFilterName = nullptr;
    }
}

// NON_MATCHING: register allocation differs throughout and the solo match is materialised with a
// conditional select instead of a branch. Control flow and results are identical.
void Arbiter::calc() {
    mSoundSourcePoolCriticalSection.lock();
    for (auto it = mActiveSoundSourceList.robustBegin(); it != mActiveSoundSourceList.robustEnd();
         ++it) {
        mSoundSourceCriticalSection.lock();
        it->spatialCalc();
        mSoundSourceCriticalSection.unlock();
    }
    mSoundSourcePoolCriticalSection.unlock();

    bool solo = false;
    if (mDebugSoloName != nullptr &&
        mDebugSoloName->getStringTop()[0] != sead::SafeStringBase<char>::cNullChar) {
        mSoundSourceCriticalSection.lock();
        mEmitterListCriticalSection.lock();
        auto emitterEnd = mActiveEmitterList.end();
        for (auto it = mActiveEmitterList.begin(); it != emitterEnd; ++it) {
            solo = it->mName != nullptr && it->mName->findIndex(*mDebugSoloName) != -1;
            it->setDebugSolo(solo);
        }
        mEmitterListCriticalSection.unlock();
        mSoundSourceCriticalSection.unlock();
        solo = true;
    }

    mSoundSourceCriticalSection.lock();
    mEmitterListCriticalSection.lock();
    auto emitterEnd = mActiveEmitterList.end();
    for (auto it = mActiveEmitterList.begin(); it != emitterEnd; ++it) {
        it->setDebugMute(solo);
        it->calc();
    }
    mEmitterListCriticalSection.unlock();
    mSoundSourceCriticalSection.unlock();

    SystemAccessor::getGroupMgr()->calc();
    if (SoundSourceUnifier* unifier = SystemAccessor::getSoundSourceUnifier())
        unifier->calc();
    if (SpeakerBalanceUnifierMgr* mgr = SystemAccessor::getSpeakerBalanceUnifierMgr())
        mgr->calc();

    mSoundSourcePoolCriticalSection.lock();
    for (auto it = mActiveSoundSourceList.robustBegin(); it != mActiveSoundSourceList.robustEnd();
         ++it) {
        mSoundSourceCriticalSection.lock();
        if (it->mState == 7 && !it->isAttachedSound()) {
            it->kill();
            mSoundSourcePoolCriticalSection.lock();
            it->mSoundSourceId = 0;
            if (mActiveSoundSourceList.isNodeLinked(&*it))
                mActiveSoundSourceList.erase(&*it);
            mSoundSourcePoolCriticalSection.unlock();
        } else {
            it->calc();
        }
        mSoundSourceCriticalSection.unlock();
    }
    mSoundSourcePoolCriticalSection.unlock();

    SystemAccessor::getGroupMgr()->resetDuckingVolume();
    mSpatialCalculatorPool->resetDirtyAll();

    if ((mDebugFlags & 2) != 0 && gSoundDebugResetRequest) {
        gSoundDebugResetRequest = false;
        gSoundDebugResetValue = 0;
    }

    mCalcCount++;
}

// NON_MATCHING: the compiler duplicates the shared allocation block for the two search ranges and
// allocates registers differently. The instructions and results are otherwise identical.
SoundSource* Arbiter::allocSoundSource() {
    mSoundSourcePoolCriticalSection.lock();

    const s32 num = mSoundSourceArray.size();
    const s32 start = mSoundSourceSearchHint;

    for (s32 i = start; i < num; i++) {
        if (mSoundSourceArray.unsafeAt(i)->mSoundSourceId == 0) {
            mSoundSourceSearchHint = start + 1;

            SoundSource* source = mSoundSourceArray.at(i);
            source->mSoundSourceId = mSoundSourceIdCounter;
            mSoundSourceIdCounter = (mSoundSourceIdCounter == -1) ? 1 : mSoundSourceIdCounter + 1;
            mActiveSoundSourceList.pushBack(source);

            mSoundSourcePoolCriticalSection.unlock();
            return source;
        }
    }

    for (s32 i = 0; i < start; i++) {
        if (mSoundSourceArray.unsafeAt(i)->mSoundSourceId == 0) {
            mSoundSourceSearchHint = (start >= num) ? 0 : start + 1;

            SoundSource* source = mSoundSourceArray.at(i);
            source->mSoundSourceId = mSoundSourceIdCounter;
            mSoundSourceIdCounter = (mSoundSourceIdCounter == -1) ? 1 : mSoundSourceIdCounter + 1;
            mActiveSoundSourceList.pushBack(source);

            mSoundSourcePoolCriticalSection.unlock();
            return source;
        }
    }

    mSoundSourcePoolCriticalSection.unlock();
    return nullptr;
}

void Arbiter::freeSoundSource(SoundSource* source) {
    if (source == nullptr)
        return;

    mSoundSourcePoolCriticalSection.lock();

    source->mSoundSourceId = 0;
    if (mActiveSoundSourceList.isNodeLinked(source))
        mActiveSoundSourceList.erase(source);

    mSoundSourcePoolCriticalSection.unlock();
}

Emitter* Arbiter::allocEmitter(sead::Heap* heap, const sead::SafeStringBase<char>& name) {
    if (heap == nullptr) {
        heap = mEmitterHeap;
        if (heap == nullptr) {
            if (mEmitterAllocateCallback != nullptr)
                mEmitterAllocateCallback->onAllocate(nullptr, nullptr, name);
            return nullptr;
        }
    }

    Emitter* emitter = new (heap, std::nothrow) Emitter();
    if (emitter == nullptr) {
        if (mEmitterAllocateCallback != nullptr)
            mEmitterAllocateCallback->onAllocate(heap, nullptr, name);
        return nullptr;
    }

    if (!emitter->initialize(name, heap)) {
        delete emitter;
        if (mEmitterAllocateCallback != nullptr)
            mEmitterAllocateCallback->onAllocate(heap, nullptr, name);
        return nullptr;
    }

    mEmitterCount++;

    if (mEmitterAllocateCallback != nullptr)
        mEmitterAllocateCallback->onAllocate(heap, emitter, name);

    return emitter;
}

void Arbiter::freeEmitter(Emitter* emitter) {
    if (emitter == nullptr)
        return;

    if (mEmitterAllocateCallback != nullptr)
        mEmitterAllocateCallback->onFree(emitter);

    mSoundSourceCriticalSection.lock();
    emitter->finalize();
    delete emitter;
    mEmitterCount--;
    mSoundSourceCriticalSection.unlock();
}

s32 Arbiter::getRequireEmitterCreateHeap(s32 num) {
    return Emitter::getRequiredMemSize() * num;
}

void Arbiter::stopAllSound() {
    mSoundSourcePoolCriticalSection.lock();
    const auto end = mActiveSoundSourceList.robustEnd();
    for (auto it = mActiveSoundSourceList.robustBegin(); it != end; ++it) {
        mSoundSourceCriticalSection.lock();
        it->stop(-1.0f, 0.0f);
        mSoundSourceCriticalSection.unlock();
    }
    mSoundSourcePoolCriticalSection.unlock();
}

void Arbiter::execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2) {
    mSoundSourcePoolCriticalSection.lock();
    const auto end = mActiveSoundSourceList.robustEnd();
    for (auto it = mActiveSoundSourceList.robustBegin(); it != end; ++it) {
        mSoundSourceCriticalSection.lock();
        it->execOnDestroyWaveAsset(assetId, waveId, unknown1, unknown2);
        mSoundSourceCriticalSection.unlock();
    }
    mSoundSourcePoolCriticalSection.unlock();
}

void Arbiter::detachGroupFromSoundSourceAll() {
    mSoundSourcePoolCriticalSection.lock();
    const auto end = mActiveSoundSourceList.robustEnd();
    for (auto it = mActiveSoundSourceList.robustBegin(); it != end; ++it) {
        it->detachSoundGroup();
    }
    mSoundSourcePoolCriticalSection.unlock();
}

void Arbiter::dumpActiveSoundSource() const {
    // The original has an empty body.
}

void Arbiter::setEmitterAllocateCallback(IEmitterAllocateCallback*) {
    // The original has an empty body: it does not store the callback.
}

void Arbiter::appendToActiveEmitterList(Emitter* emitter) {
    if (emitter == nullptr)
        return;

    mEmitterListCriticalSection.lock();
    if (!mActiveEmitterList.isNodeLinked(emitter))
        mActiveEmitterList.pushBack(emitter);
    mEmitterListCriticalSection.unlock();
}

void Arbiter::removeFromActiveEmitterList(Emitter* emitter) {
    if (emitter == nullptr)
        return;

    mEmitterListCriticalSection.lock();
    if (mActiveEmitterList.isNodeLinked(emitter))
        mActiveEmitterList.erase(emitter);
    mEmitterListCriticalSection.unlock();
}

}  // namespace aal
