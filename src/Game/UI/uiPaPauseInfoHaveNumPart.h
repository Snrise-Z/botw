#pragma once

#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The part of the pause menu's info popup that displays how many of an item the player has.
class PaPauseInfoHaveNumPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaPauseInfoHaveNumPart(eui::LayoutEx* owner);
    ~PaPauseInfoHaveNumPart() override;

    void onScreenOpenStart() override;
};
KSYS_CHECK_SIZE_NX150(PaPauseInfoHaveNumPart, 0x130);

}  // namespace uking::ui
