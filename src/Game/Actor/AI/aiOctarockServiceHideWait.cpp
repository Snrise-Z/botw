#include "Game/Actor/AI/aiOctarockServiceHideWait.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"
#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetNotSpAttackingFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

OctarockServiceHideWait::OctarockServiceHideWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OctarockServiceHideWait::~OctarockServiceHideWait() = default;

bool OctarockServiceHideWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OctarockServiceHideWait::enter_([[maybe_unused]] ksys::act::ai::InlineParamPack* params) {
    mAutoAimEnabled = ksys::act::isAttClientEnabled(mActor, "AutoAim");
    mAutoAimHiddenEnabled = ksys::act::isAttClientEnabled(mActor, "AutoAimHidden");
    changeToStandby();
}

void OctarockServiceHideWait::changeToStandby() {
    if (mAutoAimEnabled)
        ksys::act::enableAttClient(mActor, "AutoAimHidden");
    if (!mAutoAimHiddenEnabled)
        ksys::act::disableAttClient(mActor, "AutoAim");

    const f32 wait_time =
        *mMinWaitTime_s + *mMinWaitTimeRand_s * sead::GlobalRandom::instance()->getF32();
    mWaitTimer.reset(wait_time, -1.0f);

    changeChild("待機", nullptr);
}

// NON_MATCHING: pure stack frame layout difference. The target position vector, the
// InlineParamPack and the temporary safe strings are assigned different offsets within the same
// frame (the pack ends up at the bottom of the frame here and at the top in the original), and a
// few float comparisons use the equivalent alternative branch form. Every value and branch is
// identical.
void OctarockServiceHideWait::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("待機")) {
            ksys::act::disableAttClient(mActor, "AutoAimHidden");
            ksys::act::enableAttClient(mActor, "AutoAim");
            changeChild("飛び出す", nullptr);
        } else if (isCurrentChild("飛び出す")) {
            if (auto* awareness = mActor->getAwareness())
                awareness->enableSensor(0);
            changeChild("出現待機", nullptr);
        } else if (isCurrentChild("出現待機") || isCurrentChild("気づき")) {
            mActor->requestNoticeUIState(0, 0.0f);
            if (auto* awareness = mActor->getAwareness())
                awareness->disableSensor(0);
            changeChild("隠れる", nullptr);
        } else {
            changeToStandby();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("待機")) {
        if (mWaitTimer.value > sead::Mathf::epsilon()) {
            mWaitTimer.update();
            return;
        }

        if (hasEnemyTarget(mActor)) {
            const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            const f32 dx = target_pos->x - actor_pos.x;
            const f32 dz = target_pos->z - actor_pos.z;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);
            if (*mSafeAreaDist_s > distance)
                return;
            if (distance >= *mSafeAreaDist_s + *mSafeAreaDistRange_s)
                return;
        }

        ksys::act::disableAttClient(mActor, "AutoAimHidden");
        ksys::act::enableAttClient(mActor, "AutoAim");
        changeChild("飛び出す", nullptr);
        return;
    }

    if (!isCurrentChild("出現待機"))
        return;

    sead::Vector3f target_pos;
    if (!visibilityCheckMaybe(mActor->getMtx().getTranslation(), 1.0f))
        return;

    if (!getTargetAwarenessPos(&target_pos))
        return;

    mActor->requestNoticeUIState(4, 0.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("気づき", &pack);
}

void OctarockServiceHideWait::leave_() {
    if (mAutoAimEnabled)
        ksys::act::enableAttClient(mActor, "AutoAimHidden");
    if (!mAutoAimHiddenEnabled)
        ksys::act::disableAttClient(mActor, "AutoAim");

    if (auto* awareness = mActor->getAwareness())
        awareness->disableSensor(0);
    mActor->requestNoticeUIState(0, 0.0f);
}

bool OctarockServiceHideWait::isChangeable() const {
    if (!isCurrentChild("待機"))
        return false;
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: pure codegen difference. The result is carried in a callee-saved register and
// moved to the return register in a shared epilogue instead of being written to the return
// register on each exit path, so the failure exits share the epilogue's zero return instead of
// setting it themselves; the AwarenessFilter destructor calls are merged into one shared block as
// a result. Every evaluated value and branch is identical.
bool OctarockServiceHideWait::getTargetAwarenessPos(sead::Vector3f* out) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    auto* link = getEnemyTargetLink(mActor);
    if (link && link->hasProcInCalcState()) {
        IsEnemyRaceSearchTargetFilter filter(mActor);
        while (auto* sight = awareness->getSensor(0)) {
            auto* source = sight->getSourcePool().getNextSource(&filter);
            if (!source)
                break;
            if (source->getTargetLink() == *link) {
                if (out)
                    *out = source->getLastPos();
                return true;
            }
        }
    } else {
        IsEnemyRaceSearchTargetFilter filter(mActor);
        if (auto* sight = awareness->getSensor(0)) {
            if (auto* source = sight->getSourcePool().getNextSource(&filter)) {
                if (out)
                    *out = source->getLastPos();
                return true;
            }
        }
    }

    if (auto* sense = awareness->getSensor(2)) {
        if (sense->getSourcePool().getNumSources() >= 1) {
            if (auto* source = sense->getSourcePool().getSource(0)) {
                if (*mNoticeTerrorLevel_s <= source->getTerrorLevel()) {
                    if (out)
                        *out = source->getLastPos();
                    return true;
                }
            }
        }
    }

    f32 worry_range = *mNoticeWorryRange_s;
    if (worry_range < 0.0f) {
        auto* worry_awareness = mActor->getAwareness();
        if (!worry_awareness)
            return false;

        ksys::act::AwarenessWorrySensorParam param;
        auto* worry = static_cast<ksys::act::AwarenessWorrySensor*>(worry_awareness->getSensor(3));
        worry_range = worry && worry->getParam(&param) ? param.mRadius : 0.0f;
    }
    if (!(worry_range > 0.0f))
        return false;

    IsEnemyRaceSearchTargetNotSpAttackingFilter filter(mActor);
    if (auto* worry = awareness->getSensor(3)) {
        if (auto* source = worry->getSourcePool().getNextSource(&filter)) {
            if (source->getDistance() <= worry_range) {
                if (out)
                    *out = source->getLastPos();
                return true;
            }
        }
    }
    return false;
}

void OctarockServiceHideWait::loadParams_() {
    getStaticParam(&mSafeAreaDist_s, "SafeAreaDist");
    getStaticParam(&mSafeAreaDistRange_s, "SafeAreaDistRange");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
    getStaticParam(&mMinWaitTimeRand_s, "MinWaitTimeRand");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mNoticeWorryRange_s, "NoticeWorryRange");
}

}  // namespace uking::ai
