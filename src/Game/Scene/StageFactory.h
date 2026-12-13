#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Creates the actors and objects that make up a stage.
class StageFactory {
public:
    StageFactory();
    virtual ~StageFactory();

private:
    // Only the size is known so far.
    u8 _8[0x8];  // 0x08
};
KSYS_CHECK_SIZE_NX150(StageFactory, 0x10);

}  // namespace uking
