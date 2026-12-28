#include "Game/Actor/AI/aiDrawnSwordBowSelect.h"
#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

DrawnSwordBowSelect::DrawnSwordBowSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DrawnSwordBowSelect::~DrawnSwordBowSelect() = default;

bool DrawnSwordBowSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DrawnSwordBowSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isWeaponDrawn(*mCloseWeaponIdx_s))
        changeChild("抜刀", params);
    else if (isWeaponDrawn(*mBowWeaponIdx_s))
        changeChild("抜弓", params);
    else
        changeChild("素手", params);
}

inline bool DrawnSwordBowSelect::isWeaponDrawn(s32 weapon_idx) const {
    return getEquippedWeaponByIdx(mActor, weapon_idx) &&
           isEquippedWeaponDrawnMaybe(mActor, weapon_idx);
}

// NON_MATCHING: the compiler merges the two slot loads and negates the drawn test in the
// selected branches rather than sharing the final negation with the unarmed case.
bool DrawnSwordBowSelect::shouldReselectDrawnWeaponChild() const {
    s32 slot;
    if (isCurrentChild("抜刀"))
        slot = *mCloseWeaponIdx_s;
    else if (isCurrentChild("抜弓"))
        slot = *mBowWeaponIdx_s;
    else
        return isWeaponDrawn(*mCloseWeaponIdx_s) || isWeaponDrawn(*mBowWeaponIdx_s);
    return !isWeaponDrawn(slot);
}

void DrawnSwordBowSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DrawnSwordBowSelect::loadParams_() {
    getStaticParam(&mCloseWeaponIdx_s, "CloseWeaponIdx");
    getStaticParam(&mBowWeaponIdx_s, "BowWeaponIdx");
}

}  // namespace uking::ai
