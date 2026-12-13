#pragma once

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Map/mapMubinIter.h"

namespace ksys::map {

class Object;

/// A placement object that is not an Actor. Link tags only need their placement information to be
/// set up; the rest of the actor creation flow is skipped for them.
class LinkTag : public act::BaseProc {
    SEAD_RTTI_OVERRIDE(LinkTag, act::BaseProc)

public:
    /* 0x17c */ u8 _17c[0x74];
    /* 0x1f0 */ u32 mHashId = 0;
    /* 0x1f8 */ MubinIter mMubinIter;
    /* 0x208 */ Object* mMapObject = nullptr;
};
KSYS_CHECK_SIZE_NX150(LinkTag, 0x210);

}  // namespace ksys::map
