#include "Game/UI/uiPartBase.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/UI/uiScreenEx.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

PartBase::PartBase(eui::LayoutEx* owner) : Control(owner), mOwnerScreen(nullptr) {}

void PartBase::initOwnerScreen(eui::LayoutEx* owner) {
    mOwnerScreen = sead::DynamicCast<ScreenEx>(getLayout()->mScreen);
    Control::init(owner);
}

PartBase* PartBase::getOwnerScreenPartByGroupIndex(s32 groupIndex, s32 index) {
    Control* control = mOwnerScreen->getControlByGroupIndex(groupIndex, index);
    const nn::font::detail::RuntimeTypeInfo* type_info = PartBase::GetRuntimeTypeInfoStatic();

    if (!control)
        return nullptr;

    for (const nn::font::detail::RuntimeTypeInfo* current = control->GetRuntimeTypeInfo(); current;
         current = current->m_ParentTypeInfo) {
        if (current == type_info)
            return static_cast<PartBase*>(control);
    }

    return nullptr;
}

}  // namespace uking::ui
