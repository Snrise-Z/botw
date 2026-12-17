#include "gsys/gsysModelDrawObjStream.h"

#include <gsys/gsysModelWorkBuffer.h>

namespace gsys {

ModelDrawObjStream::ModelDrawObjStream() : mCount(0), mObjectList(nullptr), mFlags(0) {}

ModelDrawObjStream::~ModelDrawObjStream() {}

// NON_MATCHING: the compiler uses a halfword-wide constant for the flag mask and schedules the
// counter reset before the flag update; the logic and the values written are identical.
void ModelDrawObjStream::begin(bool store_records, bool visible, int index) {
    mFlags = store_records ? (mFlags | 2) : (mFlags & ~2);
    mFlags = visible ? (mFlags | 1) : (mFlags & ~1);

    mCount = 0;

    void* buffer = ModelWorkBuffer::instance()->getBufferPtr(index);
    if (mFlags & 2) {
        mEntryBuffer = static_cast<Entry*>(buffer);
        mObjectList = nullptr;
    } else {
        mObjectList = static_cast<const ModelDrawObj**>(buffer);
        mEntryBuffer = nullptr;
    }
}

void ModelDrawObjStream::add(const ModelDrawObj* object, u32 value, int type) {
    if (mFlags & 2) {
        Entry* entry = &mEntryBuffer[mCount];
        ++mCount;

        entry->mValue = value;
        entry->mType = type;
        entry->mRenderFlags = object->mRenderFlags;
        entry->mLightMap = object->getReferenceLocalLightMapObj();
        entry->mUniformBlock = object->mUniformBlock;
        entry->mSlot = object->mIndex * object->mNumRenderViews + object->mViewIndex;
        entry->mOcclusionQuery = &object->mOcclusionQuery;
    } else {
        const ModelDrawObj** list = mObjectList;
        list[mCount++] = object;
    }
}

void ModelDrawObjStream::end(int index) {
    void*& buffer = ModelWorkBuffer::instance()->getBufferPtr(index);

    size_t size;
    if (mFlags & 2)
        size = mCount * sizeof(Entry);
    else
        size = mCount * sizeof(void*);

    buffer = static_cast<u8*>(buffer) + size;

    ModelWorkBuffer::instance()->roundUpBuffer(index, 0x20);
}

const ModelDrawObjStream::Entry* ModelDrawObjStream::mount() const {
    return mEntryBuffer;
}

}  // namespace gsys
