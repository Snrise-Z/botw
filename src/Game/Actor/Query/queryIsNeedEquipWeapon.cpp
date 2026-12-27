#include "Game/Actor/Query/queryIsNeedEquipWeapon.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/Query/queryASListEntryInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

IsNeedEquipWeapon::IsNeedEquipWeapon(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsNeedEquipWeapon::~IsNeedEquipWeapon() = default;

// NON_MATCHING: codegen only: the compiler merges the two equivalent "need_equip = false" paths of
// the Weapon/Equipment test into a single block that the original kept separate, and orders the
// remaining branches differently. The instruction count and the size are identical.
int IsNeedEquipWeapon::doQuery() {
    const sead::SafeString& as_name = mActor->getASList()->getCurrentASName(0, 0);
    if (as_name == "GuardUnequip")
        return 1;

    ASListEntryInfo entry;
    bool need_equip = true;
    if (mActor->getASList()->invokeSequenceCallback(0x14, &entry, 0, 0, &ksys::as::isEntryState, 0,
                                                    true))
        need_equip = entry.name != "Weapon" && entry.name != "Equipment";

    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!need_equip || !npc)
        return 0;

    if (npc->mWeaponEquipState != 0)
        return 0;

    sead::FixedSafeString<64> action_path;
    if (npc->mCurrentActionPath.isEmpty()) {
        if (npc->getRootAi()->isChildIdx0())
            npc->getRootAi()->getNames(&action_path);
        else
            npc->getRootAi()->getCurrentName(&action_path, nullptr);
    } else {
        action_path = npc->mCurrentActionPath;
    }

    sead::SafeString equipment;
    if (auto* schedule = mActor->getSchedule()) {
        bool is_rain_shelter = false;
        if (!npc->mArrivedScheduleName.isEmpty()) {
            equipment = schedule->mNodeParams.mWaitEquipment;
        } else if (act::actionPathHasTimelineNode(action_path, schedule->mTimelineName,
                                                  &is_rain_shelter)) {
            if (is_rain_shelter)
                equipment = schedule->mNodeParams.mWaitRainEquipment;
            else
                equipment = schedule->mNodeParams.mWaitEquipment;
        } else {
            equipment = schedule->mNodeParams.mMoveEquipment;
        }
    }

    return equipment == "Equip";
}

void IsNeedEquipWeapon::loadParams(const evfl::QueryArg& arg) {}

void IsNeedEquipWeapon::loadParams() {}

}  // namespace uking::query
