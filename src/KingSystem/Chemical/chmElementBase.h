#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

/// Base class for the chemical elements the game spawns in the world.
class ElementBase {
    SEAD_RTTI_BASE(ElementBase)
public:
    explicit ElementBase(sead::Heap* heap) : _8(heap) {}
    virtual ~ElementBase();

protected:
    sead::Heap* _8;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ElementBase, 0x10);

}  // namespace ksys::chm
