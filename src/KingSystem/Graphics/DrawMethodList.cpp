#include "KingSystem/Graphics/DrawMethodList.h"

#include "KingSystem/Graphics/aglDrawMethod.h"

namespace ksys {

DrawMethodList::DrawMethodList() = default;

DrawMethodList::~DrawMethodList() {
    for (s32 i = 0; i < mDrawMethods.size(); ++i) {
        agl::lyr::DrawMethod* method = mDrawMethods.unsafeAt(i);
        method->~DrawMethod();
        // The memory freed above is recycled as a singly linked list of free slots.
        *reinterpret_cast<agl::lyr::DrawMethod**>(method) = mFreeList;
        mFreeList = method;
    }
    mDrawMethods.clear();
}

}  // namespace ksys
