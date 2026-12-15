#include "aal/SpeakerBalanceUnifier.h"

#include <cfloat>
#include <cstddef>
#include <new>

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadPtrUtil.h>

#include "aal/Arbiter.h"
#include "aal/Emitter.h"
#include "aal/IUnifiable.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/SystemAccessor.h"
#include "aal/UnifierSpeakerBalanceTable.h"

namespace aal {

IUnifiable* SpeakerBalanceUnifier::toUnifiable(sead::ListNode* node) {
    return static_cast<IUnifiable*>(
        sead::PtrUtil::addOffset(node, -offsetof(IUnifiable, mListNode)));
}

namespace {

// The speaker balance move step is specified as a 0..1 ratio and is applied to the unifier's
// cached channel volumes, which are stored on the 0..255 scale of the speaker balance table.
constexpr f32 cSpeakerBalanceMoveStepScale = 255.0f;

constexpr s32 cNumSpeakerChannels = 5;

// A listener balance holds one set of speaker channel volumes and faders per output device. The
// stride between two devices still covers all six speaker channels.
constexpr s32 cNumChannelsPerDevice = 6;

const sead::SafeString cDefaultName("NoName");

}  // namespace

SpeakerBalanceUnifier::ListenerSpeakerBalance::ListenerSpeakerBalance()
    : mVolume{}, mFaders{1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f} {
    for (s32 i = 0; i < cNumChannelsPerDevice; i++)
        mVolume[DeviceType::TV][i] = 0.0f;

    for (s32 i = 0; i < cNumChannelsPerDevice; i++)
        mFaders[DeviceType::TV][i].setValueImmediate(0.0f);
}

void SpeakerBalanceUnifier::ListenerSpeakerBalance::setSpeakerBalance(
    DeviceType device, const SpeakerChannelVolume& volume, f32 step) {
    for (s32 i = 0; i < cNumSpeakerChannels; i++) {
        mFaders[device][i].moveToTargetByStep(volume.mVolume[i], step);
        mVolume[device][i] = mFaders[device][i].getValue();
    }
}

SpeakerBalanceUnifier::SpeakerBalanceUnifier()
    : mInitialized(false), mIsAllocated(false), mUnifiableEmpty(true), mEmitter(nullptr),
      mEnvFxReduction(0.0f), mFilterReduction(0.0f), mPriorityReduction(1.0f), mLpf(0.0f),
      mFilterReductionExtra(0.0f), mEnvFxFader(1.0f), mDistFilterFader(1.0f), mAttenuator(nullptr),
      mAreaActiveFlags(0xffff), mInteriorNum(0), mSpeakerBalanceMoveStep(0.0f),
      mEnvFxMoveStep(0.0f), mDistFilterMoveStep(0.0f), mUnifierVolume{}, mActive(false),
      mUseUnifierVolume(false), mReductionVolumeMax(nullptr) {}

SpeakerBalanceUnifier::~SpeakerBalanceUnifier() {
    finalize();
}

void SpeakerBalanceUnifier::initialize(s32 areaNum, sead::Heap* heap) {
    if (mInitialized)
        return;

    mAreas.tryAllocBuffer(areaNum, heap);

    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].initialize(heap);

    mListenerSpeakerBalances.tryAllocBuffer(areaNum, heap);

    mEnvFxFader.setValueImmediate(0.0f);
    mDistFilterFader.setValueImmediate(0.0f);

    setObjName(cDefaultName);

    mUnifierVolume = {};
    mInitialized = true;
}

void SpeakerBalanceUnifier::clearUnifiable() {
    mCriticalSection.lock();

    sead::ListNode* node = mUnifiableList.front();
    sead::ListNode* const end = mUnifiableList.endNode();
    while (node != end) {
        sead::ListNode* const next = node->next();
        IUnifiable* const unifiable = toUnifiable(node);
        if (unifiable->mList != nullptr) {
            unifiable->mList = nullptr;
            mUnifiableList.erase(node);
        }
        node = next;
    }

    mCriticalSection.unlock();
}

void SpeakerBalanceUnifier::finalize() {
    if (!mInitialized)
        return;

    mCriticalSection.lock();

    sead::ListNode* node = mUnifiableList.front();
    sead::ListNode* const end = mUnifiableList.endNode();
    while (node != end) {
        sead::ListNode* const next = node->next();
        IUnifiable* const unifiable = toUnifiable(node);
        if (unifiable->mList != nullptr) {
            unifiable->mList = nullptr;
            mUnifiableList.erase(node);
        }
        node = next;
    }

    mCriticalSection.unlock();

    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].finalize();

    mAreas.freeBuffer();
    mListenerSpeakerBalances.freeBuffer();
    mExtSoundHandles.freeBuffer();

    if (mReductionVolumeMax != nullptr) {
        delete[] mReductionVolumeMax;
        mReductionVolumeMax = nullptr;
    }

    mInitialized = false;
}

void SpeakerBalanceUnifier::updateFaders_() {
    for (s32 i = 0; i < mListenerSpeakerBalances.size(); ++i) {
        ListenerSpeakerBalance& balance = mListenerSpeakerBalances[i];
        for (s32 j = 0; j < cNumSpeakerChannels; ++j)
            balance.mFaders[DeviceType::TV][j].calc();
    }

    mEnvFxFader.calc();
    mDistFilterFader.calc();
}

// NON_MATCHING: the list node and the old/new list pointers are held in different registers and
// the compiler emits the inverse conditional-select form for the node; only code generation
// differs.
void SpeakerBalanceUnifier::addUnifiable(IUnifiable* unifiable) {
    mCriticalSection.lock();

    sead::ListNode* const node = unifiable ? &unifiable->mListNode : nullptr;
    sead::ListImpl* const oldList = unifiable->mList;
    if (oldList != nullptr) {
        unifiable->mList = nullptr;
        static_cast<List*>(oldList)->erase(node);
    }

    unifiable->mList = &mUnifiableList;
    mUnifiableList.pushBack(node);

    mCriticalSection.unlock();
}

// NON_MATCHING: the membership test is laid out with different branches and the list pointer is
// held in a different register; only code generation differs.
void SpeakerBalanceUnifier::removeUnifiable(IUnifiable* unifiable) {
    mCriticalSection.lock();

    sead::ListNode* const node = unifiable ? &unifiable->mListNode : nullptr;
    sead::ListImpl* const list = unifiable->mList;
    if (list == &mUnifiableList && list != nullptr) {
        unifiable->mList = nullptr;
        mUnifiableList.erase(node);
    }

    mCriticalSection.unlock();
}

void SpeakerBalanceUnifier::setRegisterCullingDistance(f32 distance) {
    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].setRegisterCullingDistance(distance);
}

// NON_MATCHING: the intermediate start result lives in a different stack slot, the success and
// failure paths are ordered differently and the returned handle is loaded in the opposite order;
// only code generation differs.
Handle SpeakerBalanceUnifier::emit(const AssetInfo& assetInfo, SoundSource::SetupInfo* setupInfo,
                                   StartResult* result) {
    if (mEmitter == nullptr) {
        if (result != nullptr)
            *result = StartResult::NoEmitter;
        return Handle::cEmptyHandle;
    }

    StartResult localResult = StartResult::Success;
    Handle handle = mEmitter->emit(assetInfo, setupInfo, &localResult);
    if (localResult < StartResult::Failed) {
        handle.getSoundSource()->setSpeakerBalanceSupplier(this);
        if (result != nullptr)
            *result = StartResult::Success;
        return handle;
    }

    if (result != nullptr)
        *result = localResult;
    return Handle::cEmptyHandle;
}

void SpeakerBalanceUnifier::initializeExtSounds(s32 num, sead::Heap* heap) {
    if (num < 1)
        return;
    if (mExtSoundHandles.isBufferReady())
        return;

    mExtSoundHandles.tryAllocBuffer(num, heap);
}

bool SpeakerBalanceUnifier::addExtSoundSource(SoundSource* source) {
    if (source == nullptr)
        return false;
    if (static_cast<s32>(source->mState) > static_cast<s32>(SoundSource::State::Playing))
        return false;
    if (source->mSpeakerBalanceSupplier != nullptr)
        return false;

    if (!mExtSoundHandles.isBufferReady())
        return false;
    if (mExtSoundHandles.size() < 1)
        return false;

    for (s32 i = 0; i < mExtSoundHandles.size(); ++i) {
        if (mExtSoundHandles[i].getSoundSource() == source)
            return false;
    }

    for (s32 i = 0; i < mExtSoundHandles.size(); ++i) {
        if (!mExtSoundHandles[i].isEnabled()) {
            mExtSoundHandles[i].attachSoundSource(source);
            source->setSpeakerBalanceSupplier(this);
            return true;
        }
    }

    return false;
}

// NON_MATCHING: the two early-out comparisons are laid out with different branches; only code
// generation differs.
bool SpeakerBalanceUnifier::isExtSoundSourceAddable(SoundSource* source) const {
    if (source == nullptr)
        return false;
    if (static_cast<s32>(source->mState) > static_cast<s32>(SoundSource::State::Playing))
        return false;
    return source->mSpeakerBalanceSupplier == nullptr;
}

void SpeakerBalanceUnifier::setAttenuator(Attenuator* attenuator) {
    mAttenuator = attenuator;
    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].setAttenuator(attenuator);
}

void SpeakerBalanceUnifier::setInteriorNum(s32 num) {
    mInteriorNum = num;
    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].setInteriorNum(num);
}

void SpeakerBalanceUnifier::setSpread(f32 spread) {
    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].setSpread(spread);
}

void SpeakerBalanceUnifier::setListenerDirectivityEnabled(bool enabled) {
    for (s32 i = 0; i < mAreas.size(); ++i)
        mAreas[i].mListenerDirectivityEnabled = enabled;
}

void SpeakerBalanceUnifier::setSpeakerBalanceMoveStep(f32 step) {
    if (step >= 0.0f)
        mSpeakerBalanceMoveStep = step * cSpeakerBalanceMoveStepScale;
}

void SpeakerBalanceUnifier::setEnvFxMoveStep(f32 step) {
    if (step >= 0.0f)
        mEnvFxMoveStep = step;
}

void SpeakerBalanceUnifier::setDistFilterMoveStep(f32 step) {
    if (step >= 0.0f)
        mDistFilterMoveStep = step;
}

// NON_MATCHING: the listener node, area index and area stride are kept in different registers, the
// stride is rematerialised instead of hoisted, and some stores are scheduled differently; only
// code generation differs.
void SpeakerBalanceUnifier::calc() {
    if (!mInitialized)
        return;

    bool active = false;
    if (mEmitter != nullptr)
        active = mEmitter->isActive();

    if (mExtSoundHandles.isBufferReady()) {
        for (s32 i = 0; i < mExtSoundHandles.size(); ++i) {
            if (mExtSoundHandles[i].isActive()) {
                active = true;
                break;
            }
        }
    }

    if (!active && !mActive)
        return;

    updateFaders_();

    mUnifiableEmpty = mUnifiableList.isEmpty();

    if (mUnifiableList.isEmpty()) {
        if (!active) {
            mEnvFxReduction = 0.0f;
            mFilterReduction = 0.0f;
            mPriorityReduction = 0.0f;
        }
        return;
    }

    mLpf = FLT_MAX;
    mFilterReductionExtra = FLT_MAX;

    ListenerMgr* const listenerMgr = SystemAccessor::getListenerMgr();
    f32 envFxMin = FLT_MAX;
    f32 filterMin = FLT_MAX;
    f32 priorityMax = -FLT_MAX;

    s32 index = 0;
    sead::ListNode* node = listenerMgr->mListenerList.firstNode();
    sead::ListNode* const listenerEnd = listenerMgr->mListenerList.endNode();
    if (node != listenerEnd) {
        do {
            if (index >= mAreas.size())
                break;

            Listener* const listener = ListenerMgr::ListenerList::getListenerFromNode(node);
            SpeakerBalanceUnifierArea& area = mAreas[index];
            area.reset();

            if (index <= 15 && (mAreaActiveFlags & (1 << index)) == 0) {
                ListenerSpeakerBalance& balance = mListenerSpeakerBalances[index];
                for (s32 i = 0; i < 6; ++i)
                    balance.mVolume[DeviceType::TV][i] = 0.0f;
                for (s32 i = 0; i < 6; ++i)
                    balance.mFaders[DeviceType::TV][i].setValueImmediate(0.0f);
                if (mReductionVolumeMax != nullptr)
                    mReductionVolumeMax[index] = 0.0f;
            } else {
                sead::Vector3f localPos;
                sead::Vector3f anglePos;

                mCriticalSection.lock();
                sead::ListNode* unNode = mUnifiableList.front();
                sead::ListNode* const unEnd = mUnifiableList.endNode();
                while (unNode != unEnd) {
                    IUnifiable* const unifiable = toUnifiable(unNode);
                    if (unifiable->mSelf != nullptr &&
                        unifiable->mSelf->calcUnifiablePositions(*listener, &localPos, &anglePos))
                        area.registerPosition(localPos, anglePos);
                    unNode = unNode->next();
                }
                mCriticalSection.unlock();

                SpeakerChannelVolume volume = {};
                sead::Buffer<SpeakerChannelVolume> buffer(1, &volume);

                f32 envFxReduction = 0.0f;
                f32 filterReduction = 0.0f;
                f32 priorityReduction = 0.0f;
                f32 reductionVolumeMax = 0.0f;
                area.calcSpeakerBalance(&buffer, &envFxReduction, &filterReduction,
                                        &priorityReduction, *listener, 1, &reductionVolumeMax);

                ListenerSpeakerBalance& balance = mListenerSpeakerBalances[index];
                balance.setSpeakerBalance(DeviceType::TV, volume, mSpeakerBalanceMoveStep);

                envFxMin = sead::Mathf::min(envFxMin, envFxReduction);
                filterMin = sead::Mathf::min(filterMin, filterReduction);
                priorityMax = sead::Mathf::max(priorityMax, priorityReduction);
                mLpf = sead::Mathf::min(mLpf, listener->mChannelVolume[1]);
                mFilterReductionExtra =
                    sead::Mathf::min(mFilterReductionExtra, listener->mChannelVolume[2]);

                if (mReductionVolumeMax != nullptr)
                    mReductionVolumeMax[index] = reductionVolumeMax;
            }

            node = node->next();
            ++index;
        } while (node != listenerEnd);
    }

    f32 envFxTarget = 0.0f;
    if (envFxMin != FLT_MAX)
        envFxTarget = envFxMin;
    f32 filterTarget = 0.0f;
    if (filterMin != FLT_MAX)
        filterTarget = filterMin;
    f32 priorityTarget = 1.0f;
    if (priorityMax != -FLT_MAX)
        priorityTarget = priorityMax;

    if (mLpf == FLT_MAX)
        mLpf = 0.0f;
    if (mFilterReductionExtra == FLT_MAX)
        mFilterReductionExtra = 0.0f;

    mEnvFxFader.moveToTargetByStep(envFxTarget, mEnvFxMoveStep);
    mEnvFxReduction = mEnvFxFader.getValue();

    mDistFilterFader.moveToTargetByStep(filterTarget, mDistFilterMoveStep);
    mFilterReduction = mDistFilterFader.getValue();

    mPriorityReduction = priorityTarget;
}

// NON_MATCHING: the volume clamp is emitted with a different maximum variant and the running
// channel maxima are spilled to the stack at different points, so registers and stack slots are
// allocated differently; only code generation differs.
void SpeakerBalanceUnifier::calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device,
                                               s32 numChannels, s32 channelIndex, f32 volume) {
    if (mUnifiableEmpty) {
        *out = mUnifierVolume;
        return;
    }

    SpeakerChannelVolume result = {};

    ListenerMgr* const listenerMgr = SystemAccessor::getListenerMgr();
    sead::ListNode* node = listenerMgr->mListenerList.firstNode();
    sead::ListNode* const end = listenerMgr->mListenerList.endNode();
    s32 index = 0;
    while (node != end) {
        if (index >= mAreas.size())
            break;

        const Listener* const listener = ListenerMgr::ListenerList::getListenerFromNode(node);
        f32 gain = volume;
        if (listener->mChannelVolume[device] >= 0.0f) {
            gain = listener->mChannelVolume[device];
            if (volume >= 0.0f)
                gain *= volume;
        }
        gain = sead::Mathf::max(gain, 0.0f);
        gain = listener->mVolume * gain / 255.0f;

        const ListenerSpeakerBalance& balance = mListenerSpeakerBalances[index];
        for (s32 i = 0; i < 5; ++i)
            result.mVolume[i] =
                sead::Mathf::max(result.mVolume[i], gain * balance.mVolume[device][i]);

        node = node->next();
        ++index;
    }

    if (mUseUnifierVolume) {
        UnifierSpeakerBalanceTable* const table =
            SystemAccessor::getSpeakerBalanceUnifierMgr()->mTable;
        const f32 totalVolumeMax = table->getTotalVolumeMax(device, mInteriorNum);
        const f32 sum = result.mVolume[0] + result.mVolume[1] + result.mVolume[2] +
                        result.mVolume[3] + result.mVolume[4];
        if (sum > totalVolumeMax) {
            const f32 ratio = totalVolumeMax / sum;
            for (s32 i = 0; i < 5; ++i)
                result.mVolume[i] *= ratio;
        }
    }

    *out = result;
    mUnifierVolume = result;
}

void SpeakerBalanceUnifier::calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device,
                                               s32 channelIndex, f32 volume) {
    calcSpeakerBalance(out, device, 0, channelIndex, volume);
}

f32 SpeakerBalanceUnifier::getEnvFxReduction() const {
    return mEnvFxReduction;
}

f32 SpeakerBalanceUnifier::getFilterReduction() const {
    return mFilterReduction + mFilterReductionExtra;
}

f32 SpeakerBalanceUnifier::getPriorityReduction() const {
    return mPriorityReduction;
}

f32 SpeakerBalanceUnifier::getLpf() const {
    return mLpf;
}

f32 SpeakerBalanceUnifier::getReductionVolumeMax(s32 channel) const {
    if (mReductionVolumeMax == nullptr)
        return 1.0f;
    return mReductionVolumeMax[channel];
}

void SpeakerBalanceUnifier::execOnAllocated(const sead::SafeStringBase<char>& name,
                                            sead::Heap* heap) {
    setObjName(name);
    mEmitter = SystemAccessor::getArbiter()->allocEmitter(heap, name);
    initParams_();
    mIsAllocated = true;
}

void SpeakerBalanceUnifier::execOnFree() {
    clearUnifiable();

    if (mEmitter != nullptr) {
        SystemAccessor::getArbiter()->freeEmitter(mEmitter);
        mEmitter = nullptr;
    }

    mExtSoundHandles.freeBuffer();
    mIsAllocated = false;
}

void SpeakerBalanceUnifier::initParams_() {
    if (mListenerSpeakerBalances.isBufferReady()) {
        for (s32 i = 0; i < mListenerSpeakerBalances.size(); ++i) {
            ListenerSpeakerBalance& balance = mListenerSpeakerBalances[i];
            for (s32 j = 0; j < cNumChannelsPerDevice; ++j)
                balance.mVolume[DeviceType::TV][j] = 0.0f;
            for (s32 j = 0; j < cNumChannelsPerDevice; ++j)
                balance.mFaders[DeviceType::TV][j].setValueImmediate(0.0f);
        }
    }

    mFilterReductionExtra = 0.0f;
    mEnvFxReduction = 0.0f;
    mFilterReduction = 0.0f;
    mPriorityReduction = 0.0f;
    mLpf = 0.0f;
    mEnvFxFader.setValueImmediate(0.0f);
    mDistFilterFader.setValueImmediate(0.0f);
    mAreaActiveFlags = 0xffff;
    mAttenuator = nullptr;
    mActive = false;
    mUseUnifierVolume = false;
    mEnvFxMoveStep = 0.0f;
    mDistFilterMoveStep = 0.0f;
    mInteriorNum = 0;
    mSpeakerBalanceMoveStep = 0.0f;

    if (mAreas.isBufferReady()) {
        for (s32 i = 0; i < mAreas.size(); ++i)
            mAreas[i].initParams();
    }
}
}  // namespace aal
