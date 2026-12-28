#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Tracks the state of a Golem's breakable chemical parts. Stored in the AI tree variable
/// "GolemChemicalController".
class GolemChemicalController : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GolemChemicalController, AITreeVariableBase)
public:
    /// The body (0x7100708d44) has not been decompiled yet; only its signature is known.
    GolemChemicalController();
    ~GolemChemicalController() override;

    struct Part {
        /// Detaches the effect callback if the event still has this part's creation ID.
        ~Part();

        /* 0x00 */ u8 _00[0xb0];
        /* 0xb0 */ u32 mState{};
        /* 0xb4 */ bool mIsChemicalVanished{};
        /* 0xb5 */ u8 _b5[0x3]{};

        /// Restores the part's chemical power and animation to their initial state.
        /// The body (0x71007086ac) has not been decompiled yet; only its signature is known.
        void reset();
    };
    KSYS_CHECK_SIZE_NX150(Part, 0xb8);

    /// Returns the part whose chemical object is named @a name, or nullptr if there is none.
    /// The body (0x7100708d6c) has not been decompiled yet; only its signature is known.
    Part* findPartByName(const sead::SafeString& name);

    /* 0x08 */ sead::Buffer<Part> mParts;
    /// Only zeroed by the constructor; no decompiled code reads or writes it yet.
    /* 0x18 */ u16 _18{};
};
KSYS_CHECK_SIZE_NX150(GolemChemicalController, 0x20);

/// Returns whether any of @a controller's parts is in the chemical vanished state.
bool hasGolemPartChemicalVanished(const GolemChemicalController* controller);

/// Adds @a part's chemical to the world, enables its power and starts its chemical animation.
/// The body (0x71007089bc) has not been decompiled yet; only its signature is known.
void activateGolemPartChemical(GolemChemicalController::Part* part);

/// Puts @a part's chemical into the state used while the golem is asleep.
/// The body (0x7100708b64) has not been decompiled yet; only its signature is known.
void applyGolemPartSleepChemicalState(GolemChemicalController::Part* part);

}  // namespace uking::act
