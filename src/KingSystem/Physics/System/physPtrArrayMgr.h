#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::phys {

/// Manager that keeps track of the registered physics pointer arrays and provides
/// the Havok memory routers used to create collision agents.
class PhysPtrArrayMgr {
    SEAD_RTTI_BASE(PhysPtrArrayMgr)
public:
    virtual ~PhysPtrArrayMgr();

    static PhysPtrArrayMgr* create(sead::Heap* heap);
    void destroy();

    void removePhysPtrArray(void* array);
};

}  // namespace ksys::phys
