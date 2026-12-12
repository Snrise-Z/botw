#pragma once

namespace uking::query {

/// Checks whether the player has escaped from the "One-Hit Obliterator" quest area.
/// @param with_trial Whether to also account for the trial's player state.
/// @return 1 if the player has escaped, otherwise 0.
int hasEscapedOneHitObliteratorQuest(bool with_trial);

}  // namespace uking::query
