#include "Game/Actor/AI/aiLandHumEnemyFindBaitWeapon.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LandHumEnemyFindBaitWeapon::LandHumEnemyFindBaitWeapon(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

LandHumEnemyFindBaitWeapon::~LandHumEnemyFindBaitWeapon() = default;

void LandHumEnemyFindBaitWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mTargetWeapon_d, "TargetWeapon", -1);
    changeChild("拾う", &pack);
}

void LandHumEnemyFindBaitWeapon::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("拾う")) {
        if (getCurrentChild()->isFinished())
            changeChild("喜ぶ");
        else
            setFailed();
    } else if (isCurrentChild("喜ぶ")) {
        changeChild("食べる");
    } else if (isCurrentChild("食べる")) {
        changeChild("怪しむ");
    } else if (isCurrentChild("怪しむ")) {
        changeToDiscardChild();
    } else if (isCurrentChild("捨てる")) {
        setFinished();
    }
}

// NON_MATCHING: the compiler computes the target position before setting up the "TargetPos"
// string and hands the summands out in different registers; the values and calls are identical.
void LandHumEnemyFindBaitWeapon::changeToDiscardChild() {
    ksys::act::ai::InlineParamPack pack;
    const sead::Vector3f target_pos =
        mActor->getMtx().getBase(2) * 2.0f + mActor->getMtx().getTranslation();
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("捨てる", &pack);
}

bool LandHumEnemyFindBaitWeapon::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void LandHumEnemyFindBaitWeapon::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LandHumEnemyFindBaitWeapon::loadParams_() {
    getDynamicParam(&mTargetWeapon_d, "TargetWeapon");
}

}  // namespace uking::ai
