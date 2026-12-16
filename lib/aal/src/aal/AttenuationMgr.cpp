#include "aal/AttenuationMgr.h"

#include <codec/seadHashCRC32.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <filedevice/seadPath.h>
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
#include "aal/AttenuationCullingReader.h"
#include "aal/AttenuationCurveListReflexer.h"
#include "aal/AttenuationDirectivity.h"
#include "aal/AttenuationDirectivityListReflexer.h"
#include "aal/AttenuationDirectivityReader.h"
#include "aal/Attenuator.h"
#include "aal/AttenuatorListReflexer.h"
#include "aal/AttenuatorReader.h"
#include "aal/Curve.h"
#include "aal/CustomCurve.h"
#include "aal/CustomCurveReader.h"
#include "aal/DebugDrawer.h"
#include "aal/Emitter.h"
#include "aal/RollOffCurve.h"
#include "aal/RollOffCurveReader.h"
#include "aal/SystemAccessor.h"
#include "aal/UnitDistanceCurve.h"
#include "aal/UnitDistanceCurveReader.h"

namespace aal {

namespace {

/// Creates the sead::SharcArchiveRes instances used to read the audio archive handed to
/// setupFromArchiveResource().
sead::DirectResourceFactory<sead::SharcArchiveRes> sArchiveFactory;

/// Default attenuator used when a name lookup fails.
const sead::SafeStringBase<char> cDefaultAttenuatorName("Default");

/// Orders attenuation components by name, for the deterministic order the manager exposes.
template <typename T>
s32 compareComponentName_(const T* lhs, const T* rhs) {
    return lhs->getObjName().compare(rhs->getObjName());
}

/// Insertion sorts @a list by component name. The original uses the insertion sort that
/// sead::ListImpl::sort performs for these managers; it is reproduced here because the sead
/// shipped with this repository implements ListImpl::sort as a merge sort instead.
template <typename T>
void sortComponentList_(sead::OffsetList<T>& list) {
    if (list.size() < 2)
        return;

    T* node = list.nth(1);
    while (true) {
        T* prev = list.prev(node);
        T* next = list.next(node);
        if (compareComponentName_(prev, node) > 0) {
            T* pos = list.prev(prev);
            while (pos && compareComponentName_(pos, node) > 0)
                pos = list.prev(pos);

            list.erase(node);
            if (pos)
                list.insertAfter(pos, node);
            else
                list.pushFront(node);
        }

        if (!next)
            break;
        node = next;
    }
}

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
      mGraphPos(300.0f, 100.0f), mGraphSize(800.0f, 400.0f), mGraphGridX(10.0f), mGraphGridY(0.1f),
      mGraphSampleCount(128), mGraphMarkerRadius(5.0f), mGraphTextColor(1.0f, 1.0f, 1.0f, 1.0f),
      mGraphBackgroundColor(0.1f, 0.1f, 0.1f, 0.5f), mGraphMarkerDistance(0.0f),
      mGraphCullingDistance(0.0f), mGraphCullingMargin(0.0f), mGraphDrawBackground(true),
      mGraphDrawCurve(true), mGraphDrawText(true), mGraphDrawn(false) {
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

Attenuator* AttenuationMgr::getAttenuator(s32 id) const {
    if (id < 0 || id >= mAttenuatorList.size())
        return nullptr;

    return mAttenuatorList.nth(id);
}

Attenuator* AttenuationMgr::findAttenuatorOrDefault(const sead::SafeStringBase<char>& name) const {
    Attenuator* attenuator = findAttenuator(name);
    return attenuator ? attenuator : mDefaultAttenuator;
}

void AttenuationMgr::setDefaultAttenuatorName(const sead::SafeStringBase<char>& name) {
    if (!mDefaultAttenuatorName)
        return;

    mDefaultAttenuatorName->copy(name);

    // The original guards the lookup separately after the copy.
    if (mDefaultAttenuatorName)
        mDefaultAttenuator = findAttenuator(*mDefaultAttenuatorName);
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

void AttenuationMgr::addCurveInner_(Curve* curve) {
    if (!curve)
        return;

    mCurveList.pushBack(curve);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
}

void AttenuationMgr::removeCurveInner_(Curve* curve) {
    mCurveList.erase(curve);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
}

void AttenuationMgr::addAttenuationDirectivityInner_(AttenuationDirectivity* directivity) {
    if (!directivity)
        return;

    mDirectivityList.pushBack(directivity);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
}

void AttenuationMgr::removeAttenuationDirectivityInner_(AttenuationDirectivity* directivity) {
    mDirectivityList.erase(directivity);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
}

void AttenuationMgr::addAttenuationCullingInner_(AttenuationCulling* culling) {
    if (!culling)
        return;

    mCullingList.pushBack(culling);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
}

void AttenuationMgr::removeAttenuationCullingInner_(AttenuationCulling* culling) {
    mCullingList.erase(culling);

    auto it = mAttenuatorList.begin();
    const auto end = mAttenuatorList.end();
    for (; it != end; ++it)
        it->solveNameToInstance();

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }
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

// NON_MATCHING: the compiler re-derives the addresses of the graph position and size members at
// every use instead of keeping them live across the draw calls, so the prologue stores fewer
// callee-saved registers and the stack frame is slightly smaller; the values, the argument order
// and the control flow are identical.
void AttenuationMgr::drawGraphBackground(DebugDrawer* drawer) {
    if (mGraphDrawn)
        return;

    drawer->drawRect(mGraphPos, mGraphSize, mGraphBackgroundColor, false, sead::Color4f::cGray);

    const sead::Color4f gridColor(0.6f, 0.6f, 0.6f, 1.0f);

    if (mGraphSize.x > 0.0f) {
        const f32 step = mGraphGridX / mGraphRange * mGraphSize.x;
        for (f32 x = 0.0f; x < mGraphSize.x; x += step)
            drawer->drawLine({mGraphPos.x + x, mGraphPos.y},
                             {mGraphPos.x + x, mGraphPos.y + mGraphSize.y}, gridColor);
    }
    drawer->drawLine({mGraphPos.x + mGraphSize.x, mGraphPos.y},
                     {mGraphPos.x + mGraphSize.x, mGraphPos.y + mGraphSize.y}, gridColor);

    if (mGraphSize.y > 0.0f) {
        const f32 step = mGraphGridY * mGraphSize.y;
        for (f32 y = 0.0f; y < mGraphSize.y; y += step)
            drawer->drawLine({mGraphPos.x, mGraphPos.y + y},
                             {mGraphPos.x + mGraphSize.x, mGraphPos.y + y}, gridColor);
    }
    drawer->drawLine({mGraphPos.x, mGraphPos.y + mGraphSize.y},
                     {mGraphPos.x + mGraphSize.x, mGraphPos.y + mGraphSize.y}, gridColor);

    mGraphDrawn = true;
}

// NON_MATCHING: the pointer arithmetic that turns a list node back into its object adds the two
// terms of the address in the opposite order; the value, size and control flow are identical.
void AttenuationMgr::removeAndDeleteAllComponents_() {
    const auto attenuatorEnd = mAttenuatorList.robustEnd();
    for (auto it = mAttenuatorList.robustBegin(); it != attenuatorEnd; ++it) {
        Attenuator* attenuator = &*it;
        mAttenuatorList.erase(attenuator);
        attenuator->destroy();
    }

    const auto curveEnd = mCurveList.robustEnd();
    for (auto it = mCurveList.robustBegin(); it != curveEnd; ++it) {
        Curve* curve = &*it;
        removeCurveInner_(curve);
        delete curve;
    }

    const auto directivityEnd = mDirectivityList.robustEnd();
    for (auto it = mDirectivityList.robustBegin(); it != directivityEnd; ++it) {
        AttenuationDirectivity* directivity = &*it;
        removeAttenuationDirectivityInner_(directivity);
        delete directivity;
    }

    const auto cullingEnd = mCullingList.robustEnd();
    for (auto it = mCullingList.robustBegin(); it != cullingEnd; ++it) {
        AttenuationCulling* culling = &*it;
        removeAttenuationCullingInner_(culling);
        delete culling;
    }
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

// NON_MATCHING: the original orders the four component lists with the insertion sort that
// sead::ListImpl::sort performs, which reorders raw list nodes; reproducing it through
// sead::OffsetList's public accessors makes each move update the element count and adds null
// checks for the list sentinel, so the four sort blocks are slightly larger than in the original
// (about 12% for the whole function). The order and all remaining code are identical; the loads
// only differ in how aggressively identical "delete the loaded buffer" tails are merged.
void AttenuationMgr::setupFromFileDevice_(sead::ArchiveFileDevice* device,
                                          const sead::SafeStringBase<char>& name, sead::Heap* heap,
                                          sead::Heap* device_heap) {
    if (!device || !device->isAvailable())
        return;

    sead::DirectoryHandle handle;
    if (device->tryOpenDirectory(&handle, sead::SafeStringBase<char>("/"))) {
        sead::DirectoryEntry entry;
        u32 entries_read = 0;
        while (device->tryReadDirectory(&entries_read, &handle, &entry, 1)) {
            if (entries_read == 0)
                break;

            if (!entry.is_directory)
                createComponentFromResourceName_(entry.name, heap);
        }
        device->tryCloseDirectory(&handle);

        sortComponentList_(mAttenuatorList);
        if (mAttenuatorListReflexer && mAttenuatorListReflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = mAttenuatorListReflexer->mList->begin();
                     it != mAttenuatorListReflexer->mList->end(); ++it)
                    static_cast<void>(*it);
            }
        }

        sortComponentList_(mCurveList);
        if (mCurveListReflexer && mCurveListReflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = mCurveListReflexer->mList->begin();
                     it != mCurveListReflexer->mList->end(); ++it)
                    static_cast<void>(*it);
            }
        }

        sortComponentList_(mDirectivityList);
        if (mDirectivityListReflexer && mDirectivityListReflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = mDirectivityListReflexer->mList->begin();
                     it != mDirectivityListReflexer->mList->end(); ++it)
                    static_cast<void>(*it);
            }
        }

        sortComponentList_(mCullingList);
        if (mCullingListReflexer && mCullingListReflexer->mList) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = mCullingListReflexer->mList->begin();
                     it != mCullingListReflexer->mList->end(); ++it)
                    static_cast<void>(*it);
            }
        }

        for (auto it = mCurveList.begin(); it != mCurveList.end(); ++it) {
            Curve* curve = &*it;
            if (RollOffCurve* roll_off = sead::DynamicCast<RollOffCurve>(curve)) {
                sead::FixedSafeString<256> path;
                makeResourcdFullPath_(&path, name, roll_off->getObjName(),
                                      sead::SafeStringBase<char>(".baroc"));

                sead::FileDevice::LoadArg arg;
                arg.path = path;
                arg.heap = device_heap;
                arg.alignment = -0x20;
                u8* data = device->tryLoad(arg);
                if (data) {
                    RollOffCurveReader reader(data);
                    roll_off->setupFromResourceReader(reader, heap);
                    operator delete(data);
                }
            } else if (CustomCurve* custom = sead::DynamicCast<CustomCurve>(curve)) {
                sead::FixedSafeString<256> path;
                makeResourcdFullPath_(&path, name, custom->getObjName(),
                                      sead::SafeStringBase<char>(".bactc"));

                sead::FileDevice::LoadArg arg;
                arg.path = path;
                arg.heap = device_heap;
                arg.alignment = -0x20;
                u8* data = device->tryLoad(arg);
                if (data) {
                    CustomCurveReader reader(data);
                    custom->setupFromResourceReader(reader, heap);
                    operator delete(data);
                }
            } else if (UnitDistanceCurve* unit_distance =
                           sead::DynamicCast<UnitDistanceCurve>(curve)) {
                sead::FixedSafeString<256> path;
                makeResourcdFullPath_(&path, name, unit_distance->getObjName(),
                                      sead::SafeStringBase<char>(".baudc"));

                sead::FileDevice::LoadArg arg;
                arg.path = path;
                arg.heap = device_heap;
                arg.alignment = -0x20;
                u8* data = device->tryLoad(arg);
                if (data) {
                    UnitDistanceCurveReader reader(data);
                    unit_distance->setupFromResourceReader(reader, heap);
                    operator delete(data);
                }
            }
        }

        for (auto it = mDirectivityList.begin(); it != mDirectivityList.end(); ++it) {
            AttenuationDirectivity* directivity = &*it;
            sead::FixedSafeString<256> path;
            makeResourcdFullPath_(&path, name, directivity->getObjName(),
                                  sead::SafeStringBase<char>(".baadr"));

            sead::FileDevice::LoadArg arg;
            arg.path = path;
            arg.heap = device_heap;
            arg.alignment = -0x20;
            u8* data = device->tryLoad(arg);
            if (data) {
                AttenuationDirectivityReader reader(data);
                directivity->setupFromResourceReader(reader);
                operator delete(data);
            }
        }

        for (auto it = mCullingList.begin(); it != mCullingList.end(); ++it) {
            AttenuationCulling* culling = &*it;
            sead::FixedSafeString<256> path;
            makeResourcdFullPath_(&path, name, culling->getObjName(),
                                  sead::SafeStringBase<char>(".baacl"));

            sead::FileDevice::LoadArg arg;
            arg.path = path;
            arg.heap = device_heap;
            arg.alignment = -0x20;
            u8* data = device->tryLoad(arg);
            if (data) {
                AttenuationCullingReader reader(data);
                culling->setupFromResourceReader(reader);
                operator delete(data);
            }
        }

        for (auto it = mAttenuatorList.begin(); it != mAttenuatorList.end(); ++it) {
            Attenuator* attenuator = &*it;
            sead::FixedSafeString<256> path;
            makeResourcdFullPath_(&path, name, attenuator->getObjName(),
                                  sead::SafeStringBase<char>(".baatn"));

            sead::FileDevice::LoadArg arg;
            arg.path = path;
            arg.heap = device_heap;
            arg.alignment = -0x20;
            u8* data = device->tryLoad(arg);
            if (data) {
                AttenuatorReader reader(data);
                attenuator->setupFromResourceReader(reader);
                operator delete(data);
            }
        }
    }
}

void AttenuationMgr::createComponentFromResourceName_(sead::SafeStringBase<char> name,
                                                      sead::Heap* heap) {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (!mgr)
        return;

    // The resource name ends in a dotted extension (e.g. ".baatn") that selects the component
    // type; rebuild it so it can be matched against the supported extensions.
    sead::FixedSafeString<64> ext;
    if (!sead::Path::getExt(&ext, name))
        return;

    sead::FixedSafeString<64> dottedExt;
    dottedExt.copy(".");
    dottedExt.append(ext);

    sead::FixedSafeString<32> baseName;
    if (!sead::Path::getBaseFileName(&baseName, name))
        return;

    if (dottedExt == ".baatn") {
        mgr->createAndAddAttenuator(baseName, heap);
    } else if (dottedExt == ".baroc") {
        mgr->createAndAddRollOffCurve(baseName, heap);
    } else if (dottedExt == ".bactc") {
        mgr->createAndAddCustomCurve(baseName, heap);
    } else if (dottedExt == ".baudc") {
        mgr->createAndAddUnitDistanceCurve(baseName, heap);
    } else if (dottedExt == ".baadr") {
        mgr->createAndAddAttenuationDirectivity(baseName, heap);
    } else if (dottedExt == ".baacl") {
        mgr->createAndAddAttenuationCulling(baseName, heap);
    }
}

void AttenuationMgr::makeResourcdFullPath_(sead::BufferedSafeStringBase<char>* out,
                                           const sead::SafeStringBase<char>& dir,
                                           const sead::SafeStringBase<char>& name,
                                           const sead::SafeStringBase<char>& ext) const {
    sead::Path::join(out, dir.cstr(), name.cstr());
    out->append(ext);
}

AttenuationCulling*
AttenuationMgr::createAndAddAttenuationCulling(const sead::SafeStringBase<char>& name,
                                               sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findAttenuationCulling(name))
        return nullptr;

    AttenuationCulling* culling = new (heap, std::nothrow) AttenuationCulling(name);
    if (!culling)
        return nullptr;

    addAttenuationCullingInner_(culling);

    if (mCullingListReflexer) {
        sead::OffsetList<AttenuationCulling>* list = mCullingListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    return culling;
}

Attenuator* AttenuationMgr::createAndAddAttenuator(const sead::SafeStringBase<char>& name,
                                                   sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findAttenuator(name))
        return nullptr;

    Attenuator* attenuator = Attenuator::create(name, heap);
    if (!attenuator)
        return nullptr;

    mAttenuatorList.pushBack(attenuator);

    if (mAttenuatorListReflexer) {
        sead::OffsetList<Attenuator>* list = mAttenuatorListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    if (mDefaultAttenuatorName)
        mDefaultAttenuator = findAttenuator(*mDefaultAttenuatorName);

    return attenuator;
}

RollOffCurve* AttenuationMgr::createAndAddRollOffCurve(const sead::SafeStringBase<char>& name,
                                                       sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findCurve(name))
        return nullptr;

    RollOffCurve* curve = new (heap, std::nothrow) RollOffCurve(name);
    if (!curve)
        return nullptr;

    addCurveInner_(curve);

    if (mCurveListReflexer) {
        sead::OffsetList<Curve>* list = mCurveListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    return curve;
}

CustomCurve* AttenuationMgr::createAndAddCustomCurve(const sead::SafeStringBase<char>& name,
                                                     sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findCurve(name))
        return nullptr;

    CustomCurve* curve = new (heap, std::nothrow) CustomCurve(name);
    if (!curve)
        return nullptr;

    addCurveInner_(curve);

    if (mCurveListReflexer) {
        sead::OffsetList<Curve>* list = mCurveListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    return curve;
}

UnitDistanceCurve*
AttenuationMgr::createAndAddUnitDistanceCurve(const sead::SafeStringBase<char>& name,
                                              sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findCurve(name))
        return nullptr;

    UnitDistanceCurve* curve = new (heap, std::nothrow) UnitDistanceCurve(name);
    if (!curve)
        return nullptr;

    addCurveInner_(curve);

    if (mCurveListReflexer) {
        sead::OffsetList<Curve>* list = mCurveListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    return curve;
}

AttenuationDirectivity*
AttenuationMgr::createAndAddAttenuationDirectivity(const sead::SafeStringBase<char>& name,
                                                   sead::Heap* heap) {
    if (name.isEmpty())
        return nullptr;

    if (findAttenuationDirectivity(name))
        return nullptr;

    AttenuationDirectivity* directivity = new (heap, std::nothrow) AttenuationDirectivity(name);
    if (!directivity)
        return nullptr;

    addAttenuationDirectivityInner_(directivity);

    if (mDirectivityListReflexer) {
        sead::OffsetList<AttenuationDirectivity>* list = mDirectivityListReflexer->mList;
        if (list) {
            for (s32 i = 0; i < 2; ++i) {
                for (auto it = list->begin(); it != list->end(); ++it)
                    static_cast<void>(*it);
            }
        }
    }

    return directivity;
}

}  // namespace aal
