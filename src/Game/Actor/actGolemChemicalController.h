#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Tracks the state of a Golem's breakable chemical parts. Stored in the AI tree variable
/// "GolemChemicalController".
class GolemChemicalController : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GolemChemicalController, AITreeVariableBase)
public:
    struct Part {
        /* 0x00 */ u8 _00[0xb0];
        /* 0xb0 */ u32 mState{};
        /* 0xb4 */ bool mIsChemicalVanished{};
        /* 0xb5 */ u8 _b5[0x3]{};
    };
    KSYS_CHECK_SIZE_NX150(Part, 0xb8);

    /* 0x08 */ sead::Buffer<Part> mParts;
};
KSYS_CHECK_SIZE_NX150(GolemChemicalController, 0x18);

/// Returns whether any of @a controller's parts is in the chemical vanished state.
bool hasGolemPartChemicalVanished(const GolemChemicalController* controller);

}  // namespace uking::act
