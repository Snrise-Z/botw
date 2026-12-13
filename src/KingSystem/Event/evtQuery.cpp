#include "KingSystem/Event/evtQuery.h"
#include <evfl/ResActor.h>
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/Event/evtActorBase.h"

namespace ksys::evt {

Query::Query(const evfl::ResQuery* query, ActorBase* parent) : mParent(parent), mQuery(query) {
    if (AIClassDef::instance()->isSystemQuery(query->name.Get()->data()))
        mIsSystemQuery = true;
}

}  // namespace ksys::evt
