#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

/// The option data of a horse, as returned by ActorLinkConstDataAccess::getHorseOptions().
/// Only the flags word has been identified so far.
class HorseOptions {
public:
    u32 getFlags() const { return mFlags; }

private:
    u8 _0[8];    // 0x0
    u32 mFlags;  // 0x8
};

}  // namespace ksys::act
