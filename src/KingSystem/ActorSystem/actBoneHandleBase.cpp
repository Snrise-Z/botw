#include "KingSystem/ActorSystem/actBoneHandleBase.h"

namespace ksys::act {

BoneHandleBase::BoneHandleBase() = default;

BoneHandleBase::~BoneHandleBase() {
#ifdef MATCHING_HACK_NX_CLANG
    // Prevent clang from eliminating the base class vtable store from this destructor.
    asm("");
#endif
}

}  // namespace ksys::act
