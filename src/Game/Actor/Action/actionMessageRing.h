#pragma once

#include <basis/seadTypes.h>
#include <container/seadRingBuffer.h>

namespace uking::action {

/// A fixed-size ring of message payloads. Returns a pointer to the next writable payload so that
/// the caller can fill it in; when the ring is full the oldest payload is overwritten.
template <typename T, s32 N>
class MessageRing : public sead::FixedRingBuffer<T, N> {
public:
    T* getNext() {
        if (this->mSize >= this->mCapacity) {
            this->mHead = this->mHead + 1 < this->mCapacity ? this->mHead + 1 : 0;
            --this->mSize;
        }
        T* item = this->unsafeGet(this->mSize);
        ++this->mSize;
        return item;
    }
};

}  // namespace uking::action
