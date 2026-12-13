#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for an agl type that is used by the game but is missing from the pinned agl
// submodule. Keep it here until agl gains it upstream.

namespace agl {

class IndexStream {
public:
    IndexStream();
    virtual ~IndexStream();

private:
    u8 _08[0x60 - 0x8];
};
KSYS_CHECK_SIZE_NX150(IndexStream, 0x60);

}  // namespace agl
