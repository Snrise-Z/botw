#include "KingSystem/System/UI/euiNormalButton.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

const char* NormalButton::getClassName() const {
    return "NormalButton";
}

NormalButton::NormalButton(const NormalButton& other, LayoutEx* layout, sead::Heap* heap)
    : AnimButton() {
    AnimButton::CloneImpl_(other, layout, heap);
}

NormalButton::~NormalButton() = default;

}  // namespace eui
