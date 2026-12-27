#include "Game/UI/uiLayer2D.h"

namespace uking::ui {

void Layer2D::doInitialize(sead::Heap* heap) {
    pushBackDrawMethod(&mDrawMethod);
}

sead::SafeString Layer2D::getRenderStepName(s32 index) const {
    static const char* const names[RenderStep_Num] = {"Layout", "Debug"};
    return sead::SafeString(names[index]);
}

s32 Layer2D::getRenderStepNum() const {
    return RenderStep_Num;
}

}  // namespace uking::ui
