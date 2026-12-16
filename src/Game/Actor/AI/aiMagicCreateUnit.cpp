#include "Game/Actor/AI/aiMagicCreateUnit.h"

namespace uking {

// NON_MATCHING: the compiler keeps the address of a different handle element in the saved
// register while unrolling the array destruction; the destruction order and the calls are
// identical.
MagicCreateUnit::~MagicCreateUnit() = default;

}  // namespace uking
