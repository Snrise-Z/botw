#include "KingSystem/ActorSystem/Reaction/actReactionSLinkEmitter.h"

#include "KingSystem/ActorSystem/Reaction/actReactionEmitSlotTable.h"

namespace ksys::reaction {

ReactionSLinkEmitter::ReactionSLinkEmitter() = default;

// NON_MATCHING: the store that clears mEmitSlotTable is placed after the branch that skips
// the delete (it is executed whether or not the pointer was null); the operations and control
// flow are otherwise identical (instruction scheduling only).
ReactionSLinkEmitter::~ReactionSLinkEmitter() {
    delete mEmitSlotTable;
    mEmitSlotTable = nullptr;
}

}  // namespace ksys::reaction
