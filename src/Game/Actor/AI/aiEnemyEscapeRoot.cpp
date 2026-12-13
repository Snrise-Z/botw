#include "Game/Actor/AI/aiEnemyEscapeRoot.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

EnemyEscapeRoot::EnemyEscapeRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyEscapeRoot::~EnemyEscapeRoot() = default;

void EnemyEscapeRoot::loadParams_() {
    if (!mActor->getParam())
        return;

    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void EnemyEscapeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (uking::act::isBlownOffDamageType(mActor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        const sead::Vector3f forward = mActor->getMtx().getBase(2);
        sead::Vector3f dir = *mTargetPos_d;
        dir -= mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        dir.normalize();

        if (dir.dot(forward) > 0.0f) {
            changeToEscapeTurnChild();
        } else {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("逃走", &pack);
        }
    } else {
        changeToEscapeTurnChild();
    }
}

void EnemyEscapeRoot::changeToEscapeTurnChild() {
    const sead::Vector3f target_pos = *mTargetPos_d;
    sead::Vector3f turn_dir = mActor->getMtx().getTranslation();
    turn_dir -= target_pos;
    turn_dir.y = 0.0f;
    turn_dir.normalize();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addVec3(turn_dir, "TurnDir", -1);
    changeChild("逃走開始振り向き", &pack);
}

void EnemyEscapeRoot::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走開始振り向き")) {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("逃走", &pack);
            return;
        }

        if (isCurrentChild("逃走終了振り向き")) {
            setFinished();
            return;
        }

        if (isCurrentChild("逃走")) {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("逃走終了振り向き", &pack);
            return;
        }
    }

    if (isCurrentChild("逃走開始振り向き") || isCurrentChild("逃走終了振り向き") ||
        isCurrentChild("逃走")) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

bool EnemyEscapeRoot::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
