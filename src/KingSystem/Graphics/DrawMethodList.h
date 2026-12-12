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

protected:
    sead::PtrArray<agl::lyr::DrawMethod> mDrawMethods;  // 0x08
    agl::lyr::DrawMethod* mFreeList = nullptr;          // 0x18
    agl::lyr::DrawMethod* mBuffer = nullptr;            // 0x20
};

/// A DrawMethodList whose storage can hold N draw methods; the storage follows the list.
template <int N>
class FixedDrawMethodList : public DrawMethodList {
public:
    ~FixedDrawMethodList() override = default;

private:
    u8 mStorage[N * sizeof(agl::lyr::DrawMethod)];  // 0x28
};

}  // namespace ksys
