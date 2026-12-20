#pragma once

#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The quest list part of the pause menu. Not decompiled yet; only the parts that the pause menu
/// itself needs are declared here.
class PauseQuest_00 : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    /// Rebuilds the quest list from the current quest data.
    void rebuildQuestList();
};

}  // namespace uking::ui
