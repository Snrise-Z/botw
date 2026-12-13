#include "Game/Actor/Horse/AI/aiHorseRiddenByNPCBase.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRiddenByNPCBase::HorseRiddenByNPCBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool HorseRiddenByNPCBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseRiddenByNPCBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* awareness = mActor->getAwareness();
    if (!awareness) {
        setFailed();
        return;
    }

    // The awareness does not have to be disabled on leave_ if it was already active when the
    // action was entered (e.g. because the actor is using it for something else).
    mWasAwarenessEnabled = true;
    if (!awareness->hasAnySensorEnabled()) {
        if (!awareness->enable()) {
            setFailed();
            return;
        }
        mWasAwarenessEnabled = false;
    }

    updateStateForDetectedActor(0, sead::Vector3f::zero, nullptr);
}

// NON_MATCHING: the original re-reads the sensor pointer and the source count on every
// inner-loop iteration and reaches the dispatch through a separate block once the best state
// becomes greater than one; this build keeps the sensor and pool in registers and merges the
// exits. Register allocation also differs. The sources visited and the values are identical.
void HorseRiddenByNPCBase::calc_() {
    auto* awareness = mActor->getAwareness();
    if (!awareness) {
        setFailed();
        return;
    }

    sead::Vector3f target_pos = sead::Vector3f::zero;
    ksys::act::BaseProcLink* target_link = nullptr;
    u32 state = 0;

    for (s32 sensor_idx = 0; sensor_idx < 4; ++sensor_idx) {
        auto* sensor = awareness->getSensor(sensor_idx);
        if (sensor && sensor->getSourcePool().getNumSources() >= 1) {
            // Only the first source that is not ignored is considered for each sensor.
            for (s32 i = 0; i < sensor->getSourcePool().getNumSources(); ++i) {
                auto* source = sensor->getSourcePool().getSource(i);
                if (!source)
                    break;

                if (shouldIgnoreAwarenessSource(source, sensor_idx))
                    continue;

                u32 source_state = source->getNoticeLevel();
                if (sensor_idx == 2 && source->getTerrorLevel() >= 2.0f)
                    source_state = 2;

                if (source_state > state) {
                    state = source_state;
                    target_pos = source->getMtx().getTranslation();
                    target_link = &source->getTargetLink();
                }
                break;
            }
        }

        if (state > 1)
            break;
    }

    updateStateForDetectedActor(state, target_pos, target_link);
}

void HorseRiddenByNPCBase::leave_() {
    auto* awareness = mActor->getAwareness();
    if (awareness && !mWasAwarenessEnabled)
        awareness->disable();
}

void HorseRiddenByNPCBase::loadParams_() {
    getStaticParam(&mIsEscapeFromSameActorType_s, "IsEscapeFromSameActorType");
}

// NON_MATCHING: register allocation differs: the original returns the result of the profile
// comparison directly, while this build materialises it in a callee-saved register across the
// accessor destructor. The comparison and its result are identical.
bool HorseRiddenByNPCBase::shouldIgnoreAwarenessSource(ksys::act::AwarenessSource* source,
                                                       s32 sensorIndex) const {
    // When escaping from the same actor type is enabled, actors with the same profile as this
    // actor are not ignored.
    if (*mIsEscapeFromSameActorType_s)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
        return false;

    return accessor.getProfile() == mActor->getProfile();
}

void HorseRiddenByNPCBase::updateStateForDetectedActor(u32 state, const sead::Vector3f& pos,
                                                       ksys::act::BaseProcLink* link) {
    auto* child = getCurrentChild();
    if (!child || child->isFinished() || child->isFailed()) {
        if (state >= 2) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(pos, "TargetPos", -1);
            changeChild("逃走", &pack);
            return;
        }

        changeChild("徘徊");
        return;
    }

    if (child->isChangeable() && isCurrentChild("徘徊") && state >= 2) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("逃走", &pack);
    }
}

}  // namespace uking::ai
