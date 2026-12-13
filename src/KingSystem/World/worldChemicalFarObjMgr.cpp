#include "KingSystem/World/worldChemicalFarObjMgr.h"

#include "KingSystem/World/worldChemicalFarObj.h"

namespace ksys::world {

// NON_MATCHING: clang emits the zero-initialization stores of the object buffer and the update
// lists in a different order and granularity than the original. Every field is zero-initialized.
ChemicalFarObjMgr::ChemicalFarObjMgr() = default;

// NON_MATCHING: the original outlines the buffer/list cleanup into a helper that receives the
// address of the first member; here the helper is an ordinary member function and receives the
// object pointer instead. The same members are freed.
ChemicalFarObjMgr::~ChemicalFarObjMgr() {
    destroyObjects_();
}

void ChemicalFarObjMgr::destroyObjects_() {
    mList3.freeBuffer();
    mList2.freeBuffer();
    mList1.freeBuffer();
    mObjects.freeBuffer();
}

}  // namespace ksys::world
