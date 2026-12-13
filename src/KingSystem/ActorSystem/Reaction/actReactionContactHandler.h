#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace ksys::reaction {

class ReactionMgr;

/// Handles reaction contacts for the actors created by ReactionMgr.
class ReactionContactHandler {
public:
    virtual ~ReactionContactHandler();

private:
    /* 0x08 */ u8 _08[0x20];
    /* 0x28 */ ReactionMgr* mMgr = nullptr;
    /* 0x30 */ act::BaseProc* mProcs[5] = {};
};
KSYS_CHECK_SIZE_NX150(ReactionContactHandler, 0x58);

}  // namespace ksys::reaction
