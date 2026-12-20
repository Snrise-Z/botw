#pragma once

#include <nn/font/font_Util.h>
#include <type_traits>
#include "nn/ui2d/ui2d_DynamicCast.h"

namespace nn::ui2d {

/// If obj is an instance of the class pointed to by the type T (or a class derived from it),
/// returns obj cast to T. Otherwise returns nullptr.
///
/// Always inlined because the original performs the type walk, including the guarded type
/// information lookup, directly in its callers.
template <typename T, typename Base>
__attribute__((always_inline)) T DynamicCastMaybe(Base* obj) {
    using ClassType = typename std::remove_pointer<T>::type;

    const auto* targetTypeInfo = ClassType::GetRuntimeTypeInfoStatic();
    if (obj == nullptr)
        return nullptr;

    for (const auto* typeInfo = obj->GetRuntimeTypeInfo(); typeInfo != nullptr;
         typeInfo = typeInfo->m_ParentTypeInfo) {
        if (typeInfo == targetTypeInfo)
            return static_cast<T>(obj);
    }

    return nullptr;
}

}  // namespace nn::ui2d

namespace eui {
class PictureEx;
class TextBoxEx;
class WindowEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;

/// The UI code casts panes to eui::TextBoxEx with the out-of-line copy of this instantiation (see
/// ui2dDynamicCastMaybe.cpp); declaring it here keeps the cast out of line everywhere.
extern template eui::TextBoxEx* DynamicCast<eui::TextBoxEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);

}  // namespace nn::ui2d

namespace ksys::ui {
class TagProcessor;
}  // namespace ksys::ui

namespace nn::font {
template <typename T>
class TagProcessorBase;

/// The layout code tests whether a pane is a picture or a window before deleting it; the
/// out-of-line instantiations live in ui2dDynamicCastMaybe.cpp.
extern template bool IsDerivedFrom<eui::PictureEx, nn::ui2d::Pane>(const nn::ui2d::Pane* obj);
extern template bool IsDerivedFrom<eui::WindowEx, nn::ui2d::Pane>(const nn::ui2d::Pane* obj);
}  // namespace nn::font

namespace nn::ui2d {
/// Casts a font tag processor to the game's tag processor; the out-of-line instantiation lives in
/// ui2dDynamicCastMaybe.cpp.
extern template ksys::ui::TagProcessor*
DynamicCastMaybe<ksys::ui::TagProcessor*, nn::font::TagProcessorBase<unsigned short>>(
    nn::font::TagProcessorBase<unsigned short>* obj);
}  // namespace nn::ui2d
