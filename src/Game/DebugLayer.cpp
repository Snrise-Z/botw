#include "Game/DebugLayer.h"

namespace uking {

sead::SafeString DebugLayer::sRenderStepNameArray[3] = {"Opa", "Xlu", "Text"};
DebugLayer::RenderStepNameTable DebugLayer::sRenderStepNames = {3,
                                                                DebugLayer::sRenderStepNameArray};

void DebugLayer::doInitialize() {
    pushBackDrawMethod(&mDrawMethod);
}

s32 DebugLayer::getRenderStepNum() const {
    return 3;
}

sead::SafeString DebugLayer::getRenderStepName(s32 index) const {
    const s32 count = sRenderStepNames.count;
    const sead::SafeString* name = sRenderStepNames.names;
    if (static_cast<u32>(index) < static_cast<u32>(count))
        name = &name[index];
    return *name;
}

}  // namespace uking
