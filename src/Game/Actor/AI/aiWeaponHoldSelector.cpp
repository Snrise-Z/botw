#include "Game/Actor/AI/aiWeaponHoldSelector.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WeaponHoldSelector::WeaponHoldSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeaponHoldSelector::~WeaponHoldSelector() = default;

bool WeaponHoldSelector::isSelectedWeaponActive() const {
    auto* weapons = getActor()->getWeapons();
    if (!weapons)
        return false;

    return weapons->isWeaponActive(*mWeaponIdx_s);
}

bool WeaponHoldSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponHoldSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isSelectedWeaponActive())
        changeChild("納刀", params);
    else
        changeChild("抜刀", params);
}

void WeaponHoldSelector::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isSelectedWeaponActive()) {
            if (!isCurrentChild("納刀")) {
                changeChild("納刀", nullptr);
                return;
            }
        } else if (!isCurrentChild("抜刀")) {
            changeChild("抜刀", nullptr);
            return;
        }

        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!child->isChangeable())
        return;

    if (isSelectedWeaponActive()) {
        if (!isCurrentChild("納刀"))
            changeChild("納刀", nullptr);
    } else if (!isCurrentChild("抜刀")) {
        changeChild("抜刀", nullptr);
    }
}

void WeaponHoldSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WeaponHoldSelector::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

}  // namespace uking::ai
