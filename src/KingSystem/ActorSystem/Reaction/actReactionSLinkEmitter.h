#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/Reaction/actSLinkEmitter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

class ReactionEmitSlotTable;

/// Emits sound links for reaction contacts.
class ReactionSLinkEmitter {
public:
    ReactionSLinkEmitter();
    virtual ~ReactionSLinkEmitter();

private:
    /* 0x08 */ void* _08 = nullptr;
    /* 0x10 */ void* _10 = nullptr;
    /* 0x18 */ void* _18 = nullptr;
    /* 0x20 */ void* _20 = nullptr;
    /* 0x28 */ u32 _28 = 0;
    /* 0x30 */ SLinkEmitter mEmitter;
    /* 0xe8 */ ReactionEmitSlotTable* mEmitSlotTable = nullptr;
    /* 0xf0 */ sead::Vector3f _f0 = sead::Vector3f::zero;
    /* 0xfc */ u8 _fc[8] = {};
    /* 0x104 */ u8 _104 = 0;
    /* 0x108 */ void* _108 = nullptr;
    /* 0x110 */ u32 mTimers[4] = {};
};
KSYS_CHECK_SIZE_NX150(ReactionSLinkEmitter, 0x120);

}  // namespace ksys::reaction
