#include "Game/Actor/AI/aiEnemyAttackAndAway.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

EnemyAttackAndAway::EnemyAttackAndAway(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyAttackAndAway::~EnemyAttackAndAway() = default;

// NON_MATCHING: codegen only. The compiler stores the copied actor position with one wider store
// instead of the two separate stores of the original, and it materialises the zero used for the
// vertical component of the direction before the copy instead of right before its use. Every
// call, branch and stored value is identical.
void EnemyAttackAndAway::enter_(ksys::act::ai::InlineParamPack* params) {
    // The enemy withdraws from the target when the target is closer than the away distance and
    // the nav mesh is not clear along the direction that points away from it.
    if (uking::act::isBlownOffDamageType(mActor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Guarding) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        if (isTargetWithinAwayStartDist() && !isAwayDirectionClear()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("戦闘離脱", &pack);
            return;
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("戦闘攻撃", &pack);
}

// NON_MATCHING: codegen only. As in enter_, the copied actor position is stored with one wider
// store and the zero of the direction's vertical component is materialised earlier; in addition
// the temporary direction is placed at a different offset on the stack. Every call, branch and
// stored value is identical.
void EnemyAttackAndAway::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘攻撃") && getCurrentChild()->isFinished() &&
            isTargetWithinAwayStartDist() && !isAwayDirectionClear()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("戦闘離脱", &pack);
            return;
        }

        setFinished();
        return;
    }

    // Keep the attacking child informed about the target's position.
    if (isCurrentChild("戦闘攻撃"))
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

// NON_MATCHING: codegen only. As in enter_, the copied actor position is stored with one wider
// store and the zero of the direction's vertical component is materialised earlier instead of
// right before its use. Every call, branch and stored value is identical.
bool EnemyAttackAndAway::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;

    if (!isCurrentChild("戦闘攻撃") || !getCurrentChild()->isFinished())
        return true;

    // The AI is only still running while the enemy withdraws from the target.
    if (isTargetWithinAwayStartDist() && !isAwayDirectionClear())
        return false;

    return true;
}

bool EnemyAttackAndAway::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EnemyAttackAndAway::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAwayStartDist_s, "AwayStartDist");
    getStaticParam(&mCheckCliffDist_s, "CheckCliffDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
