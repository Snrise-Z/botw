#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class UniteButton;
}

namespace uking::ui {

/// Base class of the map app parts that show the player's position and let the player
/// toggle it with a button.
class MapPlayerPartBase : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MapPlayerPartBase(eui::LayoutEx* owner);
    ~MapPlayerPartBase() override = default;

    /// Enables or disables the button of the part.
    void setButtonActive(bool active);

    /// Returns whether the button of the part is active.
    bool isButtonActive() const;

private:
    eui::UniteButton* mButton = nullptr;  // 0x130
};
KSYS_CHECK_SIZE_NX150(MapPlayerPartBase, 0x138);

}  // namespace uking::ui
