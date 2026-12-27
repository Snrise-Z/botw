#include "KingSystem/Event/evtEventFlowMgr.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace ksys::evt {

void EventFlowMgr::ActorSlot::assignToActor(act::Actor* actor) {
    mIsUsed = true;
    mActor = actor;
    mHasTag = act::InfoData::instance()->hasTag(actor->getName().cstr(),
                                                act::tags::AppendUniqueNameToEntryPointName);
    if (mHasTag && !mActor->getUniqueName())
        mHasTag = false;
}

}  // namespace ksys::evt
