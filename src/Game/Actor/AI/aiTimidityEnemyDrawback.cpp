#include "Game/Actor/AI/aiTimidityEnemyDrawback.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

TimidityEnemyDrawback::TimidityEnemyDrawback(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TimidityEnemyDrawback::~TimidityEnemyDrawback() = default;

bool TimidityEnemyDrawback::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TimidityEnemyDrawback::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimerMin = 6;
    mTimerMax = 15;

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 dx = actor_pos.x - mTargetPos_d->x;
    const f32 dz = actor_pos.z - mTargetPos_d->z;

    if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s) {
        bool is_near_home = false;
        auto* actor = getActor();
        if (actor) {
            sead::Vector3f home_pos;
            actor->getHomePos(&home_pos);
            const sead::Vector3f pos = actor->getMtx().getTranslation();
            const f32 hdx = home_pos.x - pos.x;
            const f32 hdz = home_pos.z - pos.z;
            is_near_home = sead::Mathf::sqrt(hdx * hdx + hdz * hdz) <= *mEscapeDistFromHome_s;
        }

        if (is_near_home) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("逃走", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("発狂", &pack);
        }
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("警戒", &pack);
}

void TimidityEnemyDrawback::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TimidityEnemyDrawback::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走")) {
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const f32 dx = actor_pos.x - mTargetPos_d->x;
            const f32 dz = actor_pos.z - mTargetPos_d->z;

            if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s) {
                mPanickedFromEscape = true;

                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("発狂", &pack);
            } else {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("警戒", &pack);
            }
        } else {
            // The remaining children have no outcome of their own, so defer to this AI's state.
            if (isFinished())
                setFinished();
            else
                setFailed();
        }
    } else if (child->isChangeable() && !isCurrentChild("逃走")) {
        const bool is_frenzy = isCurrentChild("発狂");

        // The timer ticks down while the target is lost and is reset to a random value in
        // [TimerMin, TimerMax] while the target can be seen.
        f32& timer = mTimer;
        bool is_target_lost;
        if (isTargetOutOfRangeOrOccluded()) {
            ksys::Timer::update(&timer, -1.0f);
            is_target_lost = true;
        } else {
            s32 value = mTimerMin;
            if (mTimerMax != mTimerMin) {
                value +=
                    static_cast<s32>(sead::GlobalRandom::instance()->getU32(mTimerMax - mTimerMin));
            }
            timer = static_cast<f32>(value);
            is_target_lost = false;
        }

        if (is_frenzy) {
            if (!is_target_lost)
                child->setDynamicParam(*mTargetPos_d, "TargetPos");

            if (timer <= 0.0f) {
                setFinished();
                return;
            }

            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const f32 dx = actor_pos.x - mTargetPos_d->x;
            const f32 dz = actor_pos.z - mTargetPos_d->z;

            if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s) {
                if (mPanickedFromEscape) {
                    bool is_near_home = false;
                    auto* actor = getActor();
                    if (actor) {
                        sead::Vector3f home_pos;
                        actor->getHomePos(&home_pos);
                        const sead::Vector3f pos = actor->getMtx().getTranslation();
                        const f32 hdx = home_pos.x - pos.x;
                        const f32 hdz = home_pos.z - pos.z;
                        is_near_home =
                            sead::Mathf::sqrt(hdx * hdx + hdz * hdz) <= *mEscapeDistFromHome_s;
                    }

                    if (is_near_home) {
                        ksys::act::ai::InlineParamPack pack;
                        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                        changeChild("逃走", &pack);
                    } else {
                        ksys::act::ai::InlineParamPack pack;
                        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                        changeChild("発狂", &pack);
                    }
                }
            } else {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("警戒", &pack);
            }
        } else {
            if (!is_target_lost)
                child->setDynamicParam(*mTargetPos_d, "TargetPos");

            if (timer <= 0.0f) {
                setFinished();
                return;
            }

            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const f32 dx = actor_pos.x - mTargetPos_d->x;
            const f32 dz = actor_pos.z - mTargetPos_d->z;

            if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s) {
                bool is_near_home = false;
                auto* actor = getActor();
                if (actor) {
                    sead::Vector3f home_pos;
                    actor->getHomePos(&home_pos);
                    const sead::Vector3f pos = actor->getMtx().getTranslation();
                    const f32 hdx = home_pos.x - pos.x;
                    const f32 hdz = home_pos.z - pos.z;
                    is_near_home =
                        sead::Mathf::sqrt(hdx * hdx + hdz * hdz) <= *mEscapeDistFromHome_s;
                }

                if (is_near_home) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                    changeChild("逃走", &pack);
                } else {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                    changeChild("発狂", &pack);
                }
            }
        }
    }

    // Stop remembering the failed escape once the target is far enough away again.
    if (mPanickedFromEscape) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;

        if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s)
            return;

        mPanickedFromEscape = false;
    }
}

bool TimidityEnemyDrawback::isTargetOutOfRangeOrOccluded() const {
    sead::Vector3f forward;
    sead::Vector3f pos;
    if (auto* awareness = getActor()->getAwareness()) {
        forward.x = awareness->mBodyMtx(0, 2);
        forward.y = awareness->mBodyMtx(1, 2);
        forward.z = awareness->mBodyMtx(2, 2);
        pos = awareness->mSightPosition;
    } else {
        const sead::Matrix34f& mtx = getActor()->getMtx();
        forward.x = mtx(0, 2);
        forward.y = mtx(1, 2);
        forward.z = mtx(2, 2);
        mtx.getTranslation(pos);
    }

    return !uking::act::isPosInConeAndUnobstructed(
        *getEnemyTargetAttentionPos(getActor()), pos, forward, *mLostRange_s, *mLostVMin_s,
        *mLostVMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.0f);
}

void TimidityEnemyDrawback::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mEscapeDistFromHome_s, "EscapeDistFromHome");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
