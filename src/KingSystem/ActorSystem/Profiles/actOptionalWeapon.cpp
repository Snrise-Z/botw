#include "KingSystem/ActorSystem/Profiles/actOptionalWeapon.h"

#include <basis/seadNew.h>

namespace ksys::act {

OptionalWeapon* OptionalWeapon::construct(const BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) OptionalWeapon(arg);
}

// NON_MATCHING: the 1.0f initial value of _944 is materialised directly instead of being loaded
// from the shared constant in read-only data; the rest of the constructor is identical.
OptionalWeapon::OptionalWeapon(const BaseProc::CreateArg& arg) : Actor(arg) {
    _83c = 0;
}

// NON_MATCHING: the compiler recomputes the member addresses for every destructor call instead of
// keeping them live across calls, so fewer registers are saved. The destruction order is identical;
// the generated virtual destructor thunks share this difference.
OptionalWeapon::~OptionalWeapon() {}

}  // namespace ksys::act
