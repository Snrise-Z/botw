#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class ISpatialCalculatorFactory;

/// Pool of spatial calculators. Only the methods called from decompiled code are modelled.
class SpatialCalculatorPool {
public:
    SpatialCalculatorPool();
    virtual ~SpatialCalculatorPool();

    void initialize(s32 num, sead::Heap* heap, ISpatialCalculatorFactory* factory);
    void finalize();

    void resetDirtyAll();

private:
    u8 _08[0x30 - 0x08];
};

KSYS_CHECK_SIZE_NX150(SpatialCalculatorPool, 0x30);

}  // namespace aal
