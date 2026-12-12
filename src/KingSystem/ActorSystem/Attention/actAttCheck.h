#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AttClient;

/// Per-check runtime state, filled in by res::AttCheck::check() and stored in
/// AttClient::mChecks (one entry per res::AttClient check).
class AttCheck {
public:
    /* 0x00 */ sead::Matrix34f mMtx;
};
KSYS_CHECK_SIZE_NX150(AttCheck, 0x30);

}  // namespace ksys::act
