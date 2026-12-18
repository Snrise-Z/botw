#include "Game/Actor/AI/aiSiteBossThrowIceRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler schedules the stores that initialise the
// members in a different order; the same members are initialised to the same values.
SiteBossThrowIceRoot::SiteBossThrowIceRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    ;
}

SiteBossThrowIceRoot::~SiteBossThrowIceRoot() {
    ;
}

bool SiteBossThrowIceRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossThrowIceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addInt(*mIgnitionNum_s, "IgnitionNum", -1);
    changeChild("弾生成", &pack);
}

void SiteBossThrowIceRoot::leave_() {
    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!site_boss)
        return;

    for (s32 i = 0; i < 9; ++i)
        site_boss->mChildActors.sendMsg800005C(i);
}

void SiteBossThrowIceRoot::changeToFireProjectileChild(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("弾発射", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the temporaries in different stack
// slots and registers and fetches the current child a different number of times; the computed
// values and all calls are identical.
void SiteBossThrowIceRoot::calc_() {
    auto* cc = getActor()->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, getActor());

    const sead::Vector3f target_pos = *mTargetPos_d;
    sead::Vector3f dir = target_pos - getActor()->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, sead::Mathf::pi2(),
                                       0.0f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);

    if (isCurrentChild("弾生成")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeToFireProjectileChild(target_pos);
        return;
    }

    auto* child = getCurrentChild();

    if (isCurrentChild("弾発射")) {
        setDynamicParam(target_pos, "TargetPos");
        child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            mIsWaitingForChildDevices = true;

            {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(target_pos, "TargetPos", -1);
                changeChild("発射後待機", &pack);
            }

            mTimer.reset(9000.0f);
            mFlags.set(Flag::Changeable);
        }
        return;
    }

    setDynamicParam(target_pos, "TargetPos");

    if (mIsWaitingForChildDevices) {
        if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
            bool any_calc = false;
            bool any_stopped = false;
            for (s32 i = 0; i < 9; ++i) {
                auto& link = site_boss->mChildActors.mChildDeviceLinks[i];
                if (!link.hasProc())
                    continue;

                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&link, &accessor);
                any_calc |= accessor.isStateCalc();
                const bool stopped = accessor.isStopFromStopTimer();
                any_stopped |= stopped;
                if (stopped)
                    break;
            }

            if (any_calc) {
                if (any_stopped)
                    return;

                mTimer.update();
                if (mTimer.value > sead::Mathf::epsilon())
                    return;
            }
        }
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        setFinished();
}

void SiteBossThrowIceRoot::loadParams_() {
    getStaticParam(&mIgnitionNum_s, "IgnitionNum");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
