#include "Game/AutoPlacement/AutoPlacementInfo.h"

namespace uking {

namespace {

const char* const sNonAutoPlacementAreaNamesData[] = {
    "NonAutoPlacementEnemy", "NonAutoPlacementAnimal", "NonAutoPlacementInsect",
    "NonAutoPlacementFish",  "NonAutoPlacementBird",   "NonAutoPlacementMaterial",
    "NonEnemySearchPlayer",
};

}  // namespace

const char* const* sNonAutoPlacementAreaNames = sNonAutoPlacementAreaNamesData;

}  // namespace uking
