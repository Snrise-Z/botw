#include "aal/SpeakerBalanceUnifierMgr.h"

#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <nn/os.h>

#include "aal/Interior.h"
#include "aal/InteriorSet.h"
#include "aal/ListenerMgr.h"
#include "aal/OutputDevice.h"
#include "aal/Settings.h"
#include "aal/SpeakerBalanceUnifier.h"
#include "aal/SystemAccessor.h"
#include "aal/UnifierSpeakerBalanceTable.h"

namespace aal {

// NON_MATCHING: the compiler materialises the four small speaker-balance step constants with
// immediate moves instead of copying them out of the literal pool, and schedules the independent
// member stores in a different order. Every field still receives the same value.
SpeakerBalanceUnifierMgr::SpeakerBalanceUnifierMgr()
    : mInitialized(false), mTable(nullptr), mRegisterCullingDistance(0.0f), mInteriorNum(-1),
      mListenerDirectivityEnabled(false), mCullingDistanceNear(40.0f), mCullingDistanceFar(780.0f),
      mSpeakerBalanceMoveStep(0.1f), mEnvFxMoveStep(0.3f), mDistFilterMoveStep(0.3f),
      mSpread(0.75f), mCalcStartTick(nn::os::GetSystemTick().value), mCalcElapsedTicks(0),
      mCalcTicksMax(0x4b7e502b) {
    mUnifierList.initOffset(0x58);
    mInteriorSizeTable = nullptr;
    mFlags.setBit(0);
}

SpeakerBalanceUnifierMgr::~SpeakerBalanceUnifierMgr() {
    finalize();
}

// NON_MATCHING: the original additionally materialises a dead zero-initialised local on the stack
// and reloads it once; the compiler folds that away here. Only the instruction schedule differs.
void SpeakerBalanceUnifierMgr::initialize(const InitializeArg& arg, sead::Heap* heap) {
    if (mInitialized)
        return;

    Settings* settings = SystemAccessor::getSettings();
    if (!settings)
        return;

    if (OutputDevice* device = settings->mOutputDevice) {
        const s32 num = device->getNumOfInteriorMax();
        mInteriorSizeTable = new (heap, 8) f32[num];
        mNumInteriorMax = num;
        for (s32 i = 0; i < mNumInteriorMax; i++)
            mInteriorSizeTable[i] = 1.0f;
    }

    mTable = new (heap, 8) UnifierSpeakerBalanceTable();
    mTable->initialize(heap);
    setupInteriorSize();

    mUnifiers.allocBuffer(arg.mUnifierNum, heap, 8);
    for (s32 i = 0; i < mUnifiers.capacity(); i++) {
        SpeakerBalanceUnifier* unifier = new (heap, 8) SpeakerBalanceUnifier();
        unifier->initialize(SystemAccessor::getListenerMgr()->getListenerNumMax(), heap);
        mUnifiers.pushBack(unifier);
    }

    mUnifierList.clear();
    mInteriorNum = -1;
    mName.clear();
    mInitialized = true;
}

void SpeakerBalanceUnifierMgr::finalize() {
    if (!mInitialized)
        return;

    mUnifierList.clear();

    if (mUnifiers.isBufferReady()) {
        for (s32 i = 0; i < mUnifiers.size(); i++) {
            mUnifiers[i]->finalize();
            delete mUnifiers[i];
        }
        mUnifiers.freeBuffer();
    }

    if (mTable) {
        delete mTable;
        mTable = nullptr;
    }

    if (mInteriorSizeTable) {
        delete mInteriorSizeTable;
        mInteriorSizeTable = nullptr;
    }

    mInitialized = false;
}

// NON_MATCHING: the original additionally materialises a dead zero-initialised local on the stack
// and reloads it once; the compiler folds that away here. Only the instruction schedule differs.
void SpeakerBalanceUnifierMgr::setupInteriorSize() {
    Settings* settings = SystemAccessor::getSettings();
    if (!settings)
        return;

    OutputDevice* device = settings->mOutputDevice;
    if (!device) {
        for (s32 i = 0; i < mNumInteriorMax; i++)
            mInteriorSizeTable[i] = 1.0f;
        return;
    }

    InteriorSet* set = device->mInteriorSet;
    if (!set) {
        for (s32 i = 0; i < mNumInteriorMax; i++)
            mInteriorSizeTable[i] = 1.0f;
        return;
    }

    const s32 num = set->getNumOfInterior();
    for (s32 i = 0; i < num; i++) {
        Interior* interior = set->getInterior(i);
        mInteriorSizeTable[i] = interior ? interior->getInteriorSizeAsInGameLength() : 1.0f;
    }
}

void SpeakerBalanceUnifierMgr::calc() {
    if (!mInitialized)
        return;

    mCalcStartTick = nn::os::GetSystemTick().value;
    auto it = mUnifierList.begin();
    const auto end = mUnifierList.end();
    for (; it != end; ++it)
        it->calc();
    mCalcElapsedTicks = nn::os::GetSystemTick().value - mCalcStartTick;
}

void SpeakerBalanceUnifierMgr::setupUnifierSpeakerBalanceTable() {
    if (mTable)
        mTable->makeTable();
}

void SpeakerBalanceUnifierMgr::setRegisterCullingDistance(f32 distance) {
    mRegisterCullingDistance = distance;

    mCriticalSection.lock();
    auto it = mUnifierList.begin();
    const auto end = mUnifierList.end();
    for (; it != end; ++it)
        it->setRegisterCullingDistance(distance);
    mCriticalSection.unlock();
}

SpeakerBalanceUnifier*
SpeakerBalanceUnifierMgr::allocSpeakerBalanceUnifier(const sead::SafeStringBase<char>& name,
                                                     sead::Heap* heap) {
    mCriticalSection.lock();

    SpeakerBalanceUnifier* result = nullptr;
    for (s32 i = 0; i < mUnifiers.size(); i++) {
        SpeakerBalanceUnifier* unifier = mUnifiers[i];
        if (unifier->mIsAllocated)
            continue;

        unifier->execOnAllocated(name, heap);
        unifier->setRegisterCullingDistance(mRegisterCullingDistance);
        mUnifierList.pushBack(unifier);
        result = unifier;
        break;
    }

    mCriticalSection.unlock();
    return result;
}

void SpeakerBalanceUnifierMgr::freeSpeakerBalanceUnifier(SpeakerBalanceUnifier* unifier) {
    if (!unifier)
        return;

    mCriticalSection.lock();
    if (mUnifierList.isNodeLinked(unifier))
        mUnifierList.erase(unifier);
    unifier->execOnFree();
    mCriticalSection.unlock();
}

}  // namespace aal
