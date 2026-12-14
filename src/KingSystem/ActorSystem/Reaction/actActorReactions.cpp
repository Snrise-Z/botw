#include "KingSystem/ActorSystem/Reaction/actActorReactions.h"
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"

namespace ksys::reaction {

ActorReactions::ActorReactions() : mUnits(), mPreDeleteDone(false) {}

void ActorReactions::calc() {
    for (s32 i = 0; i < mUnits.size(); ++i)
        mUnits[i]->calc();
}

}  // namespace ksys::reaction
