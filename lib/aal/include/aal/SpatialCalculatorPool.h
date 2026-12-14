#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/SpatialCalculator.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class ISpatialCalculatorFactory;

/// Pool of spatial calculators. The pool preallocates a fixed number of calculators and
/// hands them out to sound sources. `alloc()` reuses a calculator that is already set up
/// with the requested setting; otherwise it picks a free slot.
class SpatialCalculatorPool {
public:
    SpatialCalculatorPool();
    virtual ~SpatialCalculatorPool();

    void initialize(s32 num, sead::Heap* heap, ISpatialCalculatorFactory* factory);
    void finalize();

    SpatialCalculator* alloc(const SpatialCalculator::Setting& setting, bool forceNew);
    void free(SpatialCalculator* calc);

    void resetDirtyAll();

private:
    /// One entry of the pool: a calculator and the hash of the setting it is set up with.
    struct Entry {
        SpatialCalculator* calculator;  // 0x00
        u32 settingHash;                // 0x08
    };

    /// Bounds-clamped slot access: indices outside the array fall back to the first slot,
    /// mirroring the behaviour of the array wrapper used by the original code.
    Entry* getEntry(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mNum) ? mEntries + index : mEntries;
    }

    s32 mNum;                             // 0x08
    Entry* mEntries;                      // 0x10
    s32 mNumCreated;                      // 0x18
    s32 mSearchIndex;                     // 0x1c
    u32 mDirtyCounter;                    // 0x20
    ISpatialCalculatorFactory* mFactory;  // 0x28
};

KSYS_CHECK_SIZE_NX150(SpatialCalculatorPool, 0x30);

}  // namespace aal
