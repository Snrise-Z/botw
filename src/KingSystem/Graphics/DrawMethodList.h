#pragma once

#include <container/seadPtrArray.h>
#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Utils/Types.h"

namespace agl::lyr {
class Layer;
}

namespace ksys {

/// A list of draw methods backed by caller-provided fixed storage.
class DrawMethodList {
public:
    DrawMethodList();
    virtual ~DrawMethodList();

    sead::PtrArray<agl::lyr::DrawMethod>& getDrawMethods() { return mDrawMethods; }

    /// Allocates `count` draw methods from `buffer` and adds them to the list.
    void init(s32 count, agl::lyr::DrawMethod* buffer);
    /// Adds the draw method at `index` to `layer`, to be drawn at `renderStep`.
    void addToLayer(s32 index, agl::lyr::Layer* layer, u32 renderStep);
    /// Removes the draw method at `index` from the renderer.
    void removeFromRenderer(s32 index);

protected:
    sead::PtrArray<agl::lyr::DrawMethod> mDrawMethods;  // 0x08
    agl::lyr::DrawMethod* mFreeList = nullptr;          // 0x18
    agl::lyr::DrawMethod* mBuffer = nullptr;            // 0x20
};

}  // namespace ksys
