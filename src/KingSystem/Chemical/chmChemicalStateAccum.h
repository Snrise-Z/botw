#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// Accumulated chemical state for an object, stored as a buffer of state entries.
class ChemicalStateAccum {
public:
    class Buffer {
    public:
        virtual ~Buffer() { freeBuffer(); }

        void freeBuffer() {
            if (mPtr) {
                delete[] mPtr;
                mPtr = nullptr;
                mSize = 0;
            }
        }

    private:
        s32 mSize = 0;         // 0x08
        void* mPtr = nullptr;  // 0x10
    };

    virtual ~ChemicalStateAccum() = default;

    void freeBuffer() { mBuffer.freeBuffer(); }

private:
    Buffer mBuffer;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ChemicalStateAccum, 0x20);

}  // namespace ksys::chm
