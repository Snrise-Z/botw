#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::world {

class ChemicalFarObj;

/// Owns the far chemical objects and the lists used to update them.
class ChemicalFarObjMgr {
public:
    ChemicalFarObjMgr();
    virtual ~ChemicalFarObjMgr();

private:
    /// Frees the object buffer and the update lists.
    [[gnu::noinline]] void destroyObjects_();

    sead::CriticalSection mCriticalSection;   // 0x08
    sead::Buffer<ChemicalFarObj> mObjects;    // 0x48
    sead::PtrArray<ChemicalFarObj> mList1{};  // 0x58
    sead::PtrArray<ChemicalFarObj> mList2{};  // 0x68
    sead::PtrArray<ChemicalFarObj> mList3{};  // 0x78
    s32 mIndex = 0;                           // 0x88
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObjMgr, 0x90);

}  // namespace ksys::world
