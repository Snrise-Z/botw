#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// The system task that drives the game's main loop. The real class lives in Nintendo's gsys
/// library, which is not part of this repository.
class SystemTask {
public:
    static SystemTask* instance();

    void __auto0(s32 value);
};

}  // namespace gsys
