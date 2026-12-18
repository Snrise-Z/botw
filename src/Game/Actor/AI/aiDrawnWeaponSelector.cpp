#include "Game/Actor/AI/aiDrawnWeaponSelector.h"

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

DrawnWeaponSelector::DrawnWeaponSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DrawnWeaponSelector::~DrawnWeaponSelector() = default;

bool DrawnWeaponSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DrawnWeaponSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChildByDrawnWeapon(params);
}

void DrawnWeaponSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DrawnWeaponSelector::loadParams_() {}

bool DrawnWeaponSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool DrawnWeaponSelector::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

void DrawnWeaponSelector::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;
    if (!child->isChangeable())
        return;
    changeChildByDrawnWeapon(nullptr);
}

// NON_MATCHING: codegen only. The compiler keeps the weapon type mask four bytes higher in the
// stack frame, and therefore addresses it relative to the stack pointer instead of the frame
// pointer; it also emits the operands of the bit-clearing AND in the opposite order. All calls,
// branches and values are identical.
void DrawnWeaponSelector::changeChildByDrawnWeapon(ksys::act::ai::InlineParamPack* params) {
    u32 mask = 0;
    calcDrawnWeaponMask(&mask);

    if (mask & (1u << Bow)) {
        if (!isCurrentChild("弓装備"))
            changeChild("弓装備", params);
        return;
    }

    // A shield only matters in combination with a one-handed sword.
    const u32 shield = mask & (1u << Shield);
    mask &= ~shield;

    if (mask & (1u << Sword)) {
        if (shield) {
            if (!isCurrentChild("剣盾装備"))
                changeChild("剣盾装備", params);
        } else if (!isCurrentChild("剣装備")) {
            changeChild("剣装備", params);
        }
        return;
    }

    if (mask & (1u << GreatSword)) {
        if (!isCurrentChild("大剣装備"))
            changeChild("大剣装備", params);
        return;
    }

    if (mask & (1u << Spear)) {
        if (!isCurrentChild("槍装備"))
            changeChild("槍装備", params);
        return;
    }

    if (!isCurrentChild("素手"))
        changeChild("素手", params);
}

}  // namespace uking::ai
