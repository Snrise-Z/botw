#include "Game/Event/eventGameEventSystemQuery.h"

#include <evfl/Query.h>
#include <evfl/ResActor.h>
#include <ore/StringView.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Query/queryUtil.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Event/evtActorBase.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtQuery.h"

namespace uking::event {

// NON_MATCHING: the compiler tail-merges the identical "return 1" arms of the four tag lookups
// into one shared block and materialises the StringView comparison as a boolean, so the block
// layout and register allocation differ. The lookups and their order are identical.
int getItemGetDemoGrade(ksys::act::Actor* actor, const evfl::ParamAccessor* accessor) {
    bool use_last_try_get_item_name = false;
    ore::StringView check_target_actor_name;

    if (accessor) {
        accessor->FindBool(&use_last_try_get_item_name, "UseLastTryGetItemName");
        accessor->FindString(&check_target_actor_name, "CheckTargetActorName");

        if (use_last_try_get_item_name) {
            auto* item = uking::ui::PauseMenuDataMgr::instance()->getLastAddedItem();
            if (!item->isInInventory())
                return 0;
            if (item->getName().isEmpty())
                return 0;
            if (ksys::act::hasTag(item->getName(), ksys::act::tags::ApplyHighGradeGetDemo))
                return 2;
            if (ksys::act::hasTag(item->getName(), ksys::act::tags::ApplyDeluxeGetDemo))
                return 1;
            return 0;
        }

        if (!check_target_actor_name.empty()) {
            const sead::SafeString target_name(check_target_actor_name.data());
            if (target_name.isEmpty())
                return 0;
            if (ksys::act::hasTag(target_name, ksys::act::tags::ApplyHighGradeGetDemo))
                return 2;
            if (ksys::act::hasTag(target_name, ksys::act::tags::ApplyDeluxeGetDemo))
                return 1;
            return 0;
        }
    }

    if (actor) {
        if (ksys::act::hasTag(actor, ksys::act::tags::ApplyHighGradeGetDemo))
            return 2;
        if (ksys::act::hasTag(actor, ksys::act::tags::ApplyDeluxeGetDemo))
            return 1;
        return 0;
    }

    const sead::SafeString& name = sead::SafeString::cEmptyString;
    if (name.isEmpty())
        return 0;
    if (ksys::act::hasTag(name, ksys::act::tags::ApplyHighGradeGetDemo))
        return 2;
    if (ksys::act::hasTag(name, ksys::act::tags::ApplyDeluxeGetDemo))
        return 1;
    return 0;
}

// NON_MATCHING: the compiler materialises the StringView equality result as a boolean inside the
// comparison loop instead of keeping the comparison result and testing it at the end, so the
// block layout and register allocation differ. The logic is identical.
bool isTargetActorNameMatch(ksys::act::Actor* actor, const evfl::ParamAccessor* accessor) {
    ore::StringView actor_name;
    ore::StringView check_target_actor_name;

    if (accessor) {
        accessor->FindString(&actor_name, "ActorName");
        accessor->FindString(&check_target_actor_name, "CheckTargetActorName");

        if (!check_target_actor_name.empty())
            return actor_name == check_target_actor_name;
    }

    if (!actor)
        return false;

    return actor->getName() == actor_name.data();
}

bool isProfileWeaponBow(const sead::SafeString& profile) {
    return profile == "WeaponBow";
}

bool isProfileArmor(const sead::SafeString& profile) {
    return profile == "Armor";
}

bool isProfileWeaponShield(const sead::SafeString& profile) {
    return profile == "WeaponShield";
}

bool isProfileWeaponSwordOrSpear(const sead::SafeString& profile) {
    return profile == "WeaponSmallSword" || profile == "WeaponLargeSword" ||
           profile == "WeaponSpear";
}

// NON_MATCHING: the compiler folds the "CheckTreasure" lookup into the length-based switch the
// other string comparisons are compiled to (and therefore does not tail-call
// isTargetActorNameMatch), so the switch case set, block layout and register allocation differ.
// Every name comparison and dispatch target is identical.
int gameEventSystemQueryHandler(const evfl::QueryArg& arg) {
    auto* query = static_cast<ksys::evt::Query*>(arg.query_user_data);
    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(query->getParent()->getProcLink().getProc(nullptr));
    const ore::StringView name = *query->getQuery()->name.Get();

    if (name == "CheckGetDemoType")
        return getItemGetDemoGrade(actor, &arg.param_accessor);

    if (name == "CheckTreasure")
        return isTargetActorNameMatch(actor, &arg.param_accessor);

    if (name == "IsBow")
        return uking::query::testProfileIncludingSameGroupActor(actor, isProfileWeaponBow);

    if (name == "IsArrow")
        return uking::query::hasTagIncludingSameGroupActor(actor, "Arrow");

    if (name == "IsOnLinkTag")
        return actor && actor->checkBasicSig();

    if (name == "IsFaceToFaceWithPlayer") {
        auto* player_link = ksys::evt::Manager::instance()->getPlayerLink();
        if (!player_link)
            return 0;
        auto* player = player_link->getPlayer();
        if (!actor)
            return 0;
        if (!player)
            return 0;

        const sead::Vector3f actor_base = actor->getMtx().getBase(2);
        const sead::Vector3f player_base = player->getMtx().getBase(2);
        if (actor_base.dot(player_base) < -0.70710677f)
            return 1;
        return 0;
    }

    if (name == "IsProtectiveGear")
        return uking::query::testProfileIncludingSameGroupActor(actor, isProfileArmor);

    if (name == "IsShield")
        return uking::query::testProfileIncludingSameGroupActor(actor, isProfileWeaponShield);

    if (name == "IsWeapon")
        return uking::query::testProfileIncludingSameGroupActor(actor, isProfileWeaponSwordOrSpear);

    if (name == "IsRunningOnNX")
        return 1;

    return 0;
}

}  // namespace uking::event
