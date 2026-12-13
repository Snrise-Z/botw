#pragma once

#include <container/seadPtrArray.h>
#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

/// A list of draw methods backed by caller-provided fixed storage.
class DrawMethodList {
public:
    DrawMethodList();
    virtual ~DrawMethodList();

    sead::PtrArray<agl::lyr::DrawMethod>& getDrawMethods() { return mDrawMethods; }

protected:
    sead::PtrArray<agl::lyr::DrawMethod> mDrawMethods;  // 0x08
    agl::lyr::DrawMethod* mFreeList = nullptr;          // 0x18
    agl::lyr::DrawMethod* mBuffer = nullptr;            // 0x20
};

}  // namespace ksys
