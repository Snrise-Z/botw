#include "Game/UI/uiExtraStaminaGaugePart.h"

#include "Game/UI/uiUtils.h"

namespace uking::ui {

void ExtraStaminaGaugePart::init(sead::Heap* heap, eui::LayoutEx* layout) {
    StaminaGaugePart::init(heap, layout);
    if (mStateAnim)
        mStateAnim->StopAtMin();
    mStateAnim = nullptr;
}

f32 ExtraStaminaGaugePart::getGaugeRange() const {
    return 2000.0f;
}

f32 ExtraStaminaGaugePart::getMaxValue() const {
    static constexpr f32 ranges[] = {1000.0f, 2000.0f};
    const f32 value = getValue();
    const f32 max_value = ranges[value <= 1000.0f ? 0 : 1];
    return value > 0.0f ? max_value : 0.0f;
}

f32 ExtraStaminaGaugePart::getValue() const {
    return getUiExtraStamina();
}

}  // namespace uking::ui
