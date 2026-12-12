#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace agl::lyr {

/// A single draw method.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class DrawMethod : public sead::IDisposer {
public:
    virtual ~DrawMethod();

private:
    u8 _20[0x60 - sizeof(sead::IDisposer)];
};

KSYS_CHECK_SIZE_NX150(DrawMethod, 0x60);

}  // namespace agl::lyr
