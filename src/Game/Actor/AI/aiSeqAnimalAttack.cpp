#include "Game/Actor/AI/aiSeqAnimalAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"

namespace uking::ai {

SeqAnimalAttack::SeqAnimalAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqAnimalAttack::~SeqAnimalAttack() = default;

bool SeqAnimalAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: The compiler copies two target coordinates together and addresses them
// relative to the target info instead of the enemy.
void SeqAnimalAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mAttackHit = false;
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !enemy->getTargetInfo().mTargetLink.hasProc()) {
        setFailed();
        return;
    }
    mTargetPos.set(enemy->getTargetInfo().mPosition);
    {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(mTargetPos, "TargetPos", -1);
        changeChild("攻撃前", &child_params);
    }
    if (auto* spine = act::getBoneControlSpine(mActor)) {
        const f32 rate = 0.7f;
        spine->setSpineRotRateUD(&rate);
    }
}

void SeqAnimalAttack::leave_() {
    mAttackHit = false;
    clearBoneControlLookAt(mActor);
    if (auto* spine = act::getBoneControlSpine(mActor))
        spine->resetSpineRotRateUD();
}

void SeqAnimalAttack::loadParams_() {
    getStaticParam(&mIsUseAfterAttackState_s, "IsUseAfterAttackState");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
