#pragma once

#include <basis/seadTypes.h>
#include <container/seadRingBuffer.h>

namespace uking::action {

/// A fixed-size ring of message payloads. Returns a pointer to the next writable payload so that
/// the caller can fill it in; when the ring is full the oldest payload is overwritten.
template <typename T, s32 N>
class MessageRing : public sead::RingBuffer<T> {
public:
    MessageRing() { sead::RingBuffer<T>::setBuffer(N, mData); }

    T* getNext() {
        if (this->mSize >= this->mCapacity) {
            this->mHead = this->mHead + 1 < this->mCapacity ? this->mHead + 1 : 0;
            --this->mSize;
        }
        T* item = this->unsafeGet(this->mSize);
        ++this->mSize;
        return item;
    }

private:
    T mData[N];
};

}  // namespace uking::action
