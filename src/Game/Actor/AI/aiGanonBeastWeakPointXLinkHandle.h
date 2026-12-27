#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The AI tree variable shared by the actions that activate and deactivate weak points.
class GanonBeastWeakPointXLinkHandle : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GanonBeastWeakPointXLinkHandle, AITreeVariableBase)
public:
    ~GanonBeastWeakPointXLinkHandle() override;

    struct Entry {
        eft::Effect effect;
        s32 weak_point_idx = -1;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x28);

    using Entries = Entry[4];
    /* 0x08 */ Entries mEntries;

private:
    static void killAndFadeHandles(Entries& entries);
};
KSYS_CHECK_SIZE_NX150(GanonBeastWeakPointXLinkHandle, 0xa8);

}  // namespace uking
