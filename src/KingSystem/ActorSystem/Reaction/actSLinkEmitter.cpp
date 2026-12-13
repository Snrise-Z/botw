#include "KingSystem/ActorSystem/Reaction/actSLinkEmitter.h"

namespace ksys::reaction {

// NON_MATCHING: the address of the FixedSafeString buffer is computed into a different register
// and one instruction later than in the original; the constructed state is identical
// (register allocation only).
SLinkEmitter::SLinkEmitter() = default;

SLinkEmitter::~SLinkEmitter() {
    clear();
}

}  // namespace ksys::reaction
