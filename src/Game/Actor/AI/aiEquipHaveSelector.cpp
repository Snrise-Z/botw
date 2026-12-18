#include "Game/Actor/AI/aiEquipHaveSelector.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

EquipHaveSelector::EquipHaveSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EquipHaveSelector::~EquipHaveSelector() = default;

bool EquipHaveSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EquipHaveSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasNoEquipment())
        changeChild("非所持", params);
    else
        changeChild("所持", params);
}

void EquipHaveSelector::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (hasNoEquipment()) {
            if (!isCurrentChild("非所持"))
                return changeChild("非所持");
        } else if (!isCurrentChild("所持")) {
            return changeChild("所持");
        }

        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else if (child->isChangeable()) {
        if (hasNoEquipment()) {
            if (!isCurrentChild("非所持"))
                changeChild("非所持");
        } else if (!isCurrentChild("所持")) {
            changeChild("所持");
        }
    }
}

void EquipHaveSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EquipHaveSelector::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

bool EquipHaveSelector::hasNoEquipment() const {
    return getEquippedWeaponTypeBySlot(getActor(), *mWeaponIdx_s) == -1;
}

bool EquipHaveSelector::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
