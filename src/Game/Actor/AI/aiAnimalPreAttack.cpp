#include "Game/Actor/AI/aiAnimalPreAttack.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AnimalPreAttack::AnimalPreAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalPreAttack::~AnimalPreAttack() = default;

bool AnimalPreAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AnimalPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 force_end_time = *mForceEndTime_s;
    mForceEndTimeMin = force_end_time;
    mForceEndTimeMax = force_end_time + 15;
    mForceEndTimer = static_cast<f32>(
        sead::GlobalRandom::instance()->getS32Range(mForceEndTimeMin, mForceEndTimeMax));

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const f32 dist = (pos - *mTargetPos_d).length();

    // Keep the distance to the target unless the target is far away and there is no room behind
    // the actor, in which case the animal turns towards the target instead.
    if (dist > *mKeepDistCheckLength_s) {
        if (!checkNavMeshLineOfSightAwayFromTarget()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("対象を向く", &pack);
            return;
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("距離を取る", &pack);
}

// NON_MATCHING: codegen only. The compiler packs two of the stores of the (unused) forward
// direction into one wider store and assigns a different set of floating-point registers while
// scheduling the rotation matrix and the nav mesh query arguments; the direction that is checked,
// every call and every stored value are identical.
bool AnimalPreAttack::checkNavMeshLineOfSightAwayFromTarget() {
    if (!mActor)
        return false;

    // The actor's forward direction; the direction that is actually checked is the one towards the
    // target, turned by half a turn around the up axis so that it points away from it.
    sead::Vector3f dir = mActor->getMtx().getBase(2);
    dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    dir.normalize();

    sead::Matrix33f rot;
    rot.makeR(sead::Vector3f::ey * sead::Mathf::pi());
    dir *= rot;

    return uking::act::checkNavMeshLineOfSightAlongDir(*mBackCliffCheckLength_s, mActor, dir,
                                                       nullptr, 0, nullptr);
}

// NON_MATCHING: codegen only. The compiler reads the pre-attack timer through the already computed
// address of the member instead of the base object pointer; every other instruction, call and
// stored value is identical.
void AnimalPreAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    ksys::Timer::update(&mForceEndTimer, -1.0f);

    // While facing the target, the action ends once the pre-attack time has run out.
    if (isCurrentChild("対象を向く")) {
        if (mForceEndTimer <= 0.0f)
            setFinished();
    }

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const s32 dist = static_cast<s32>((pos - *mTargetPos_d).length());

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // Keep the distance to the target while the target is close and there is enough room
        // behind the actor, unless the pre-attack time has run out.
        if (static_cast<f32>(dist) <= *mKeepDistCheckLength_s &&
            !checkNavMeshLineOfSightAwayFromTarget()) {
            if (mForceEndTimer <= 0.0f) {
                setFinished();
                return;
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("距離を取る", &pack);
            return;
        }

        if (isCurrentChild("対象を向く")) {
            setFinished();
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("対象を向く", &pack);
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("距離を取る") &&
            static_cast<f32>(dist) >= *mKeepDistCheckLength_s + 1.0f) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("対象を向く", &pack);
            return;
        }

        if (isCurrentChild("対象を向く") &&
            static_cast<f32>(dist) <= *mKeepDistCheckLength_s - 1.0f &&
            !checkNavMeshLineOfSightAwayFromTarget()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("距離を取る", &pack);
            return;
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void AnimalPreAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalPreAttack::loadParams_() {
    getStaticParam(&mForceEndTime_s, "ForceEndTime");
    getStaticParam(&mKeepDistCheckLength_s, "KeepDistCheckLength");
    getStaticParam(&mBackCliffCheckLength_s, "BackCliffCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
