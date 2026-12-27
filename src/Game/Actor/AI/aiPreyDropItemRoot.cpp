#include "Game/Actor/AI/aiPreyDropItemRoot.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

PreyDropItemRoot::PreyDropItemRoot(const InitArg& arg) : PreyRoot(arg) {}

PreyDropItemRoot::~PreyDropItemRoot() = default;

bool PreyDropItemRoot::init_(sead::Heap* heap) {
    if (!PreyRoot::init_(heap))
        return false;
    mDropOnDamage = true;
    return true;
}

// NON_MATCHING: The interval comparison and selection of the timer rate are scheduled
// differently relative to the drop counter and timer stores.
void PreyDropItemRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyRoot::enter_(params);
    if (mDropOnDamage)
        applyCreateDamagedDropTable(this);
    const f32 interval = *mForceDeleteInterval_s;
    mDropCount = 0;
    if (interval < 0.0f)
        mForceDeleteTimer.reset(1.0f, 0.0f);
    else
        mForceDeleteTimer.reset(interval);
}

void PreyDropItemRoot::calc_() {
    PreyRoot::calc_();
    if (mDropCount >= *mMaxDropCount_s) {
        mForceDeleteTimer.update();
        if (mForceDeleteTimer.value <= sead::Mathf::epsilon() && !isCurrentChild("強制消去"))
            changeChild("強制消去");
    }
}

void PreyDropItemRoot::leave_() {
    if (auto* object = mActor->getMapObject())
        object->setRevivalFlagValueIf(ksys::map::ActorData::Flag::RevivalEnable, true);
    PreyRoot::leave_();
}

void PreyDropItemRoot::loadParams_() {
    PreyRoot::loadParams_();
    getStaticParam(&mMaxDropCount_s, "MaxDropCount");
    getStaticParam(&mForceDeleteInterval_s, "ForceDeleteInterval");
    getStaticParam(&mInitialVelocity_s, "InitialVelocity");
}

void PreyDropItemRoot::updateStateTransition() {
    if (!isCurrentChild("強制消去"))
        PreyRoot::updateStateTransition();
}

void PreyDropItemRoot::changeToReaction() {
    if (mDropOnDamage && mDropCount < *mMaxDropCount_s) {
        mActor->createDrops(true, false);
        if (++mDropCount < *mMaxDropCount_s)
            applyCreateDamagedDropTable(this);
    }
    if (auto* object = mActor->getMapObject())
        object->setRevivalFlagValueIf(ksys::map::ActorData::Flag::RevivalEnable, true);
    PreyRoot::changeToReaction();
}

}  // namespace uking::ai
