#include "KingSystem/ActorSystem/Reaction/actReactionSLinkEmitter.h"

#include "KingSystem/ActorSystem/Reaction/actReactionEmitSlotTable.h"

namespace ksys::reaction {

ReactionSLinkEmitter::ReactionSLinkEmitter() = default;

ReactionSLinkEmitter::~ReactionSLinkEmitter() {
    if (mEmitSlotTable) {
        delete mEmitSlotTable;
        mEmitSlotTable = nullptr;
    }
}

}  // namespace ksys::reaction
