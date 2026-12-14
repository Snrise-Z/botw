#include "aal/AttenuationMgr.h"

#include <codec/seadHashCRC32.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <math/seadVector.h>
#include <new>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSharcArchiveRes.h>

#include "aal/Arbiter.h"
#include "aal/AttenuationCulling.h"
#include "aal/AttenuationCullingListReflexer.h"
#include "aal/AttenuationCurveListReflexer.h"
#include "aal/AttenuationDirectivity.h"
#include "aal/AttenuationDirectivityListReflexer.h"
#include "aal/Attenuator.h"
#include "aal/AttenuatorListReflexer.h"
#include "aal/Curve.h"
#include "aal/Emitter.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

/// Creates the sead::SharcArchiveRes instances used to read the audio archive handed to
/// setupFromArchiveResource().
sead::DirectResourceFactory<sead::SharcArchiveRes> sArchiveFactory;

/// Default attenuator used when a name lookup fails.
const sead::SafeStringBase<char> cDefaultAttenuatorName("Default");

}  // namespace

static s32 compareAttenuatorHash_(const AttenuatorHashEntry* lhs, const AttenuatorHashEntry* rhs) {
    if (lhs->nameHash < rhs->nameHash)
        return -1;
    if (lhs->nameHash > rhs->nameHash)
        return 1;
    return 0;
}

// NON_MATCHING: the compiler materialises the graph colour constants with immediate moves instead
// of copying them from the constant pool, and schedules the member stores in a different order;
// every field is still initialised to the same value.
AttenuationMgr::AttenuationMgr()
    : mIsInitialized(false), mAttenuatorListReflexer(nullptr), mCurveListReflexer(nullptr),
      mDirectivityListReflexer(nullptr), mCullingListReflexer(nullptr), mDefaultAttenuator(nullptr),
      mDefaultAttenuatorName(nullptr), mAttenuatorName(nullptr), mAttenuatorData(nullptr),
      mAttenuatorSize(-1), mAttenuatorLoaded(false), mDirectivityName(nullptr),
      mCullingName(nullptr), mCurveIndex(-1), mComponentIndex(0xffff), mCurveName(nullptr),
      mDebugEmitter(nullptr), mDebugEmitterHandle(), mDebugEmitterPos(&sead::Vector3f::zero),
      mDebugEmitterParam(sead::Vector3f::zero.z), mDebugEmitterPrevPos(nullptr),
      mDebugEmitterVolume(1.0f), mDebugEmitterPlaying(false), mDebugEmitterVisible(false),
      mDebugEmitterFadeTime(0.1f), mDebugEmitterEnabled(true), mGraphRange(200.0f),
      mGraphPosX(300.0f), mGraphPosY(100.0f), mGraphWidth(800.0f), mGraphHeight(400.0f),
      mGraphGridX(10.0f), mGraphGridY(0.1f), mGraphSampleCount(128), mGraphMarkerRadius(5.0f),
      mGraphTextColor(1.0f, 1.0f, 1.0f, 1.0f), mGraphBackgroundColor(0.1f, 0.1f, 0.1f, 0.5f),
      mGraphMarkerDistance(0.0f), mGraphCullingDistance(0.0f), mGraphCullingMargin(0.0f),
      mGraphDrawBackground(true), mGraphDrawCurve(true), mGraphDrawText(true), mGraphDrawn(false) {
    mAttenuatorList.initOffset(-1);
    mCurveList.initOffset(-1);
    mDirectivityList.initOffset(-1);
    mCullingList.initOffset(-1);
}

AttenuationMgr::~AttenuationMgr() {
    finalize();
}

Attenuator* AttenuationMgr::findAttenuator(const sead::SafeStringBase<char>& name) const {
    if (mAttenuatorHashTable.isBufferReady()) {
        const u32 hash = sead::HashCRC32::calcStringHash(name.cstr());

        s32 low = 0;
        s32 high = mAttenuatorHashTable.size();
        while (true) {
            const s32 mid = (low + high) / 2;
            const AttenuatorHashEntry& entry = mAttenuatorHashTable[mid];
            if (entry.nameHash == hash)
                return entry.attenuator;

            if (entry.nameHash < hash) {
                if (low == mid)
                    return nullptr;
                low = mid;
            } else {
                if (high == mid)
                    return nullptr;
                high = mid;
            }
        }
    }

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it) {
        if (it->getObjName() == name)
            return &*it;
    }
    return nullptr;
}

// NON_MATCHING: the inlined sead::Buffer<AttenuatorHashEntry>::heapSort computes the half-length
// that starts the first heapify pass with a signed division and a rounding fixup instead of a
// logical shift, and the fill loop is rotated differently; the sorted order is identical.
void AttenuationMgr::createAttenuatorHashTable(sead::Heap* heap) {
    mAttenuatorHashTable.freeBuffer();

    const s32 count = mAttenuatorList.size();
    if (count <= 0)
        return;

    if (!mAttenuatorHashTable.allocBufferAssert(count, heap))
        return;

    s32 index = 0;
    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it) {
        Attenuator* attenuator = &*it;
        AttenuatorHashEntry& entry = mAttenuatorHashTable[index];
        entry.nameHash = sead::HashCRC32::calcStringHash(attenuator->getObjName().cstr());
        entry.attenuator = attenuator;
        ++index;
    }

    mAttenuatorHashTable.heapSort(compareAttenuatorHash_, 0, count - 1);
}

Curve* AttenuationMgr::findCurve(const sead::SafeStringBase<char>& name) const {
    auto it = mCurveList.begin();
    const auto end = mCurveList.end();
    for (; it != end; ++it) {
        if (it->getObjName() == name)
            return &*it;
    }
    return nullptr;
}

AttenuationDirectivity*
AttenuationMgr::findAttenuationDirectivity(const sead::SafeStringBase<char>& name) const {
    auto it = mDirectivityList.begin();
    const auto end = mDirectivityList.end();
    for (; it != end; ++it) {
        if (it->getObjName() == name)
            return &*it;
    }
    return nullptr;
}

AttenuationCulling*
AttenuationMgr::findAttenuationCulling(const sead::SafeStringBase<char>& name) const {
    auto it = mCullingList.begin();
    const auto end = mCullingList.end();
    for (; it != end; ++it) {
        if (it->getObjName() == name)
            return &*it;
    }
    return nullptr;
}

void AttenuationMgr::finalize() {
    if (!mIsInitialized)
        return;

    mAttenuatorHashTable.freeBuffer();

    if (mAttenuatorListReflexer) {
        delete mAttenuatorListReflexer;
        mAttenuatorListReflexer = nullptr;
    }
    if (mDirectivityListReflexer) {
        delete mDirectivityListReflexer;
        mDirectivityListReflexer = nullptr;
    }
    if (mCullingListReflexer) {
        delete mCullingListReflexer;
        mCullingListReflexer = nullptr;
    }
    if (mAttenuatorName) {
        delete mAttenuatorName;
        mAttenuatorName = nullptr;
    }
    if (mAttenuatorData) {
        operator delete(mAttenuatorData);
        mAttenuatorData = nullptr;
    }
    if (mDirectivityName) {
        delete mDirectivityName;
        mDirectivityName = nullptr;
    }
    if (mCullingName) {
        delete mCullingName;
        mCullingName = nullptr;
    }
    if (mCurveName) {
        delete mCurveName;
        mCurveName = nullptr;
    }
    if (mDebugEmitter) {
        mDebugEmitter->stop(0.0f);
        SystemAccessor::getArbiter()->freeEmitter(mDebugEmitter);
        mDebugEmitter = nullptr;
    }

    mIsInitialized = false;
}

void AttenuationMgr::calc() {
    if (mDebugEmitter) {
        if (mDebugEmitterPlaying && mDebugEmitterVisible) {
            if (!mDebugEmitterHandle.isActive()) {
                mDebugEmitterPlaying = false;
                mDebugEmitterPrevPos = nullptr;
                mDebugEmitterHandle.stop(0.0f, 0.0f);
            }
        }

        if (mDebugEmitterHandle.isActive())
            mDebugEmitterHandle.setVolume(mDebugEmitterVolume);
    }

    mGraphDrawn = false;
}

// NON_MATCHING: the conditional choice of the device heap is encoded with the opposite condition
// and swapped operands, and a few of the CreateArg stores are scheduled differently; the function
// has the same size and the same values.
void AttenuationMgr::setupFromArchiveResource(const void* data, size_t size, sead::Heap* heap,
                                              sead::Heap* device_heap) {
    if (!data)
        return;

    sead::Heap* target_heap = device_heap ? device_heap : heap;
    removeAndDeleteAllComponents_();

    sead::ResourceMgr::CreateArg arg;
    arg.buffer = const_cast<u8*>(static_cast<const u8*>(data));
    arg.file_size = size;
    arg.buffer_size = size;
    arg.factory = &sArchiveFactory;
    arg.heap = target_heap;
    arg.alignment = -0x20;

    sead::ArchiveRes* archive =
        sead::DynamicCast<sead::ArchiveRes>(sead::ResourceMgr::instance()->create(arg));
    if (!archive)
        return;

    sead::ArchiveFileDevice* device = new (target_heap, -0x20) sead::ArchiveFileDevice(archive);
    setupFromFileDevice_(device, sead::SafeString("Attenuation"), heap, target_heap);
    delete device;
    delete archive;
}

}  // namespace aal
