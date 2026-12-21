#include "Game/Actor/AI/aiSpearWeaponSelect.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

namespace {

/// Weapon type ids as returned by uking::ai::getEquippedWeaponTypeBySlot().
enum WeaponType : u32 {
    Sword = 0,
    GreatSword = 1,
    Spear = 2,
    Bow = 3,
    Shield = 4,
};

}  // namespace

SpearWeaponSelect::SpearWeaponSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SpearWeaponSelect::~SpearWeaponSelect() = default;

bool SpearWeaponSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SpearWeaponSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getEquippedWeaponTypeBySlot(getActor(), 0) == Spear)
        changeChild("槍装備", params);
    else
        changeChild("槍以外", params);
}

void SpearWeaponSelect::calc_() {}

void SpearWeaponSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SpearWeaponSelect::loadParams_() {}

bool SpearWeaponSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SpearWeaponSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
