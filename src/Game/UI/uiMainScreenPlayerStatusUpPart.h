#pragma once

#include "Game/UI/uiPartBase.h"

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The "player status up" part of the main screen (the bonus effect indicator).
/// Not decompiled yet; only the RTTI and the members needed by other screens are declared.
class MainScreenPlayerStatusUpPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenPlayerStatusUpPart(eui::LayoutEx* owner);
    ~MainScreenPlayerStatusUpPart() override;

    void init();
    void updateBonusEffectTimer(f32 duration, s32 type);
    void setBonusEffectIconAndName(s32 type);
    void reset();
    void syncAnimator(void* animator);
    void onCloseStart() override;
};

}  // namespace uking::ui
