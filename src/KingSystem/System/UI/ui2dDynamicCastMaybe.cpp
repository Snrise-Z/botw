#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "nn/ui2d/ui2d_DynamicCast.h"

namespace nn::ui2d {

template ksys::ui::TagProcessor*
DynamicCastMaybe<ksys::ui::TagProcessor*, nn::font::TagProcessorBase<unsigned short>>(
    nn::font::TagProcessorBase<unsigned short>* obj);

/// The UI code casts panes to eui::TextBoxEx, so the instantiation has to be emitted somewhere.
/// It lives here rather than next to TextBoxEx so that it does not hold back the out-of-line
/// type info function of the class (the compiler would turn GetRuntimeTypeInfo() into a tail call).
template eui::TextBoxEx* DynamicCast<eui::TextBoxEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);

}  // namespace nn::ui2d
