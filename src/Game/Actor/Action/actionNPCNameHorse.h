#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Asks the player for a name for a horse with the software keyboard, then finishes (name entered)
/// or fails (input cancelled).
class NPCNameHorse : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCNameHorse, ksys::act::ai::Action)
public:
    explicit NPCNameHorse(const InitArg& arg);
    ~NPCNameHorse() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

    /// Whether the horse-naming software keyboard has been shown already.
    bool mIsKeyboardShown{};  // 0x1c
    /// Whether a horse name was entered (true) or the input was cancelled (false).
    bool mIsNameDecided{};  // 0x1d
    /// Reset to -1 by the constructor and enter_(); no function in the binary reads it, so its
    /// purpose is unknown and it is left unnamed.
    s32 _20{-1};  // 0x20
};
KSYS_CHECK_SIZE_NX150(NPCNameHorse, 0x28);

}  // namespace uking::action
