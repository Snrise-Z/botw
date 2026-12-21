#include "Game/Actor/Action/actionForkToggleWeaponXLinkSleep.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

ForkToggleWeaponXLinkSleep::ForkToggleWeaponXLinkSleep(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkToggleWeaponXLinkSleep::~ForkToggleWeaponXLinkSleep() = default;

void ForkToggleWeaponXLinkSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (sead::IsDerivedFrom<uking::act::Enemy>(actor)) {
        if (actor->getWeapons() && actor->getWeapons()->getEquippedWeapon(0) &&
            actor->getWeapons()->getEquippedWeapon(0)->getXLink()) {
            switch (*mToggle_s) {
            case 0:
                actor->getWeapons()->getEquippedWeapon(0)->getXLink()->setMask(1);
                break;
            case 1:
                actor->getWeapons()->getEquippedWeapon(0)->getXLink()->toggle(1);
                break;
            case 2:
                actor->getWeapons()->getEquippedWeapon(0)->getXLink()->sleep(1);
                break;
            default:
                break;
            }
        }
    }

    mFlags.set(Flag::Changeable);
    setFinished();
}

void ForkToggleWeaponXLinkSleep::loadParams_() {
    getStaticParam(&mToggle_s, "Toggle");
}

}  // namespace uking::action
