#include "Game/Scene/StageBinder.h"

namespace uking {

// NON_MATCHING: only the structure of the base destructor is reproduced (restore the vtable and
// release the owned data object); the data object's virtual release method and its type have not
// been decompiled yet, so the body consists of just the vtable store.
StageBinder::~StageBinder() = default;

}  // namespace uking
