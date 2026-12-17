#include "Game/Actor/Action/actionChangeScheduleAnchor.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/NPC/actNpc.h"

namespace uking::action {

ChangeScheduleAnchor::ChangeScheduleAnchor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangeScheduleAnchor::~ChangeScheduleAnchor() = default;

bool ChangeScheduleAnchor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ChangeScheduleAnchor::oneShot_() {
    if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor)) {
        sead::FixedSafeString<32> name;
        name.copy(mScheduleName_d);
        name.appendWithFormat(":%s", mAnchorUniqueName_d.cstr());
        npc->mScheduleAnchorName.copy(name);
    }

    return true;
}

void ChangeScheduleAnchor::loadParams_() {
    getDynamicParam(&mScheduleName_d, "ScheduleName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
}

}  // namespace uking::action
