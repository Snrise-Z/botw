#include "Game/Actor/AI/aiAssassinBossBattle.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actEnemyAttackInterval.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

AssassinBossBattle::AssassinBossBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AssassinBossBattle::~AssassinBossBattle() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool AssassinBossBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The life value, the actor pointer and the anchor name's
// address are kept in different registers, the local target position gets a different stack slot,
// and the branches that pick the battle distance are laid out in a different order; the calls and
// the values passed to them are identical.
void AssassinBossBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) && mActor) {
        auto* enemy = static_cast<uking::act::Enemy*>(mActor);
        enemy->mGlobalNoAtkTimer.reset(
            uking::act::getRandomAttackInterval(*mIntervalIntensity_s, &enemy->mAttackInterval));
    }

    sead::Vector3f pos;
    calcTargetPos(&pos);
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = pos.x - actor_pos.x;
    const f32 dz = pos.z - actor_pos.z;

    if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mHomeDist_s) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(pos, "TargetPos", -1);
        changeChild("移動", &params);
    } else {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("様子見", &params);
    }
}

// NON_MATCHING: pure codegen difference. The life value and the parameter pack pointer are kept in
// different registers, the parameter pack and target position locals get different stack slots, and
// the branches that pick the battle distance are laid out in a different order; the same calls are
// made with the same arguments and values.
void AssassinBossBattle::calc_() {
    if (mActor)
        static_cast<uking::act::Enemy*>(mActor)->mGlobalNoAtkTimer.rate = -1.0f;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃")) {
            if (mActor) {
                auto* enemy = static_cast<uking::act::Enemy*>(mActor);
                enemy->mGlobalNoAtkTimer.reset(uking::act::getRandomAttackInterval(
                    *mIntervalIntensity_s, &enemy->mAttackInterval));
            }

            sead::Vector3f pos;
            calcTargetPos(&pos);
            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            const f32 dx = pos.x - actor_pos.x;
            const f32 dz = pos.z - actor_pos.z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mHomeDist_s ||
                sead::Mathf::abs(pos.y - actor_pos.y) > *mReturnHeight_s) {
                ksys::act::ai::InlineParamPack params;
                params.addVec3(pos, "TargetPos", -1);
                changeChild("移動", &params);
            } else {
                ksys::act::ai::InlineParamPack params;
                params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
                changeChild("様子見", &params);
            }
            return;
        }

        if (isCurrentChild("様子見")) {
            sead::Vector3f pos;
            calcTargetPos(&pos);
            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            const f32 dx = pos.x - actor_pos.x;
            const f32 dz = pos.z - actor_pos.z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mHomeDist_s ||
                sead::Mathf::abs(pos.y - actor_pos.y) > *mReturnHeight_s) {
                ksys::act::ai::InlineParamPack params;
                params.addVec3(pos, "TargetPos", -1);
                changeChild("移動", &params);
            } else {
                setFailed();
            }
        } else {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("様子見", &params);
        }
    } else if (child->isChangeable() && !isCurrentChild("攻撃") && isCurrentChild("様子見") &&
               mActor &&
               static_cast<uking::act::Enemy*>(mActor)->mGlobalNoAtkTimer.value <=
                   sead::Mathf::epsilon()) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("攻撃", &params);
        return;
    }

    if (isCurrentChild("移動")) {
        sead::Vector3f pos;
        calcTargetPos(&pos);
        getCurrentChild()->setDynamicParam(pos, "TargetPos");
    } else {
        getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
    }
}

void AssassinBossBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool AssassinBossBattle::handleMessage_(const ksys::Message& message) {
    return false;
}

KSYS_ALWAYS_INLINE inline void AssassinBossBattle::calcTargetPos(sead::Vector3f* pos) const {
    auto* actor = mActor;

    s32 life = 1;
    if (auto* life_ptr = actor->getLife())
        life = *life_ptr;

    const float* dist;
    if (static_cast<f32>(life) < static_cast<f32>(actor->getMaxHp()) * *mDyingLifeRatio_s ||
        (life <= 0 && *mDyingLifeRatio_s < 0.0f))
        dist = mBattleDist_s;
    else
        dist = mBattleDistSecond_s;

    calcAnchorOffsetTargetPos(pos, actor, mAnchorName_s, *dist);
}

void AssassinBossBattle::loadParams_() {
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getStaticParam(&mHomeDist_s, "HomeDist");
    getStaticParam(&mBattleDist_s, "BattleDist");
    getStaticParam(&mDyingLifeRatio_s, "DyingLifeRatio");
    getStaticParam(&mBattleDistSecond_s, "BattleDistSecond");
    getStaticParam(&mAnchorName_s, "AnchorName");
    getStaticParam(&mReturnHeight_s, "ReturnHeight");
}

}  // namespace uking::ai
