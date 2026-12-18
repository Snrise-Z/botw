#include "Game/Actor/AI/aiRepeatByLargeDamage.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

RepeatByLargeDamage::RepeatByLargeDamage(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RepeatByLargeDamage::~RepeatByLargeDamage() = default;

bool RepeatByLargeDamage::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool RepeatByLargeDamage::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool RepeatByLargeDamage::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RepeatByLargeDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    mJustEntered = true;
    changeChild("吹っ飛び", params);
}

void RepeatByLargeDamage::calc_() {
    if (mJustEntered) {
        mJustEntered = false;
        return;
    }

    auto* damage_mgr = mActor->getDamageMgr();
    if (!damage_mgr)
        return;

    // Damage types below 0x10 are the ordinary hit reactions; only the special ones repeat the
    // child.
    if (damage_mgr->getDamageType() < 0x10)
        return;

    changeChild("吹っ飛び");
}

void RepeatByLargeDamage::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RepeatByLargeDamage::loadParams_() {}

}  // namespace uking::ai
