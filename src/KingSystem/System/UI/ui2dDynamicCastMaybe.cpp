#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiWindowEx.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "nn/font/nnFontUtil.h"
#include "nn/ui2d/ui2d_DynamicCast.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace nn::ui2d {

template ksys::ui::TagProcessor*
DynamicCastMaybe<ksys::ui::TagProcessor*, nn::font::TagProcessorBase<unsigned short>>(
    nn::font::TagProcessorBase<unsigned short>* obj);

/// The UI code casts panes to eui::TextBoxEx, so the instantiation has to be emitted somewhere.
/// It lives here rather than next to TextBoxEx so that it does not hold back the out-of-line
/// type info function of the class (the compiler would turn GetRuntimeTypeInfo() into a tail call).
template eui::TextBoxEx* DynamicCast<eui::TextBoxEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);

/// NON_MATCHING: the placeholder header of eui::PartsEx declares GetRuntimeTypeInfoStatic out of
/// line, so this copy calls it while the original inlines the type information guard here; the
/// lookup itself is identical.
template eui::PartsEx* DynamicCast<eui::PartsEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);

}  // namespace nn::ui2d

namespace nn::font {

/// The layout code tests whether a pane is a picture or a window before it calculates the pane's
/// bounds; these are the out-of-line instantiations of that test.
///
/// NON_MATCHING: the compiler schedules the null check before the type information guard instead
/// of after it (see nn::font::IsDerivedFrom); the lookup itself is identical.
template bool IsDerivedFrom<eui::PictureEx, nn::ui2d::Pane>(const nn::ui2d::Pane* obj);

/// NON_MATCHING: the compiler schedules the null check before the type information guard instead
/// of after it (see nn::font::IsDerivedFrom); the lookup itself is identical.
template bool IsDerivedFrom<eui::WindowEx, nn::ui2d::Pane>(const nn::ui2d::Pane* obj);

}  // namespace nn::font
