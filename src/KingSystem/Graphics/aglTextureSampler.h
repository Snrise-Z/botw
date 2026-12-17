#pragma once

// agl::TextureSampler now lives in the agl library; this compatibility header keeps the game-side
// includes (and sead's SafeArray instantiation) working.
#include "common/aglTextureSampler.h"
