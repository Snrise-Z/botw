#include "Game/Actor/AI/aiDamageAttrSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

DamageAttrSelect::DamageAttrSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DamageAttrSelect::~DamageAttrSelect() = default;

bool DamageAttrSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler tests the switch cases in a different order and inverts some of
// the comparison branches; the conditions and the selected children are identical.
void DamageAttrSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = getActor()->getDamageMgr();
    if (!damage_mgr) {
        changeChild("非該当", params);
        return;
    }

    const s32 damage_type = damage_mgr->getDamageType();
    bool matches;
    switch (*mOption_s) {
    case -1:
        matches = damage_type <= *mKeyAttribute_s;
        break;
    case 1:
        matches = damage_type >= *mKeyAttribute_s;
        break;
    case 0:
        matches = damage_type == *mKeyAttribute_s;
        break;
    default:
        matches = false;
        break;
    }
    if (matches)
        changeChild("該当", params);
    else
        changeChild("非該当", params);
}

void DamageAttrSelect::calc_() {}

bool DamageAttrSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool DamageAttrSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void DamageAttrSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DamageAttrSelect::loadParams_() {
    getStaticParam(&mKeyAttribute_s, "KeyAttribute");
    getStaticParam(&mOption_s, "Option");
}

}  // namespace uking::ai
