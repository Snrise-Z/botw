#include "Game/Actor/AI/aiStalEnemySleep.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

StalEnemySleep::StalEnemySleep(const InitArg& arg) : SleepNormal(arg) {}

StalEnemySleep::~StalEnemySleep() = default;

bool StalEnemySleep::init_(sead::Heap* heap) {
    return SleepNormal::init_(heap);
}

void StalEnemySleep::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getMtx().getBase(mNoticeTargetPos, 0);
    mNoticeTargetPos.normalize();
    SleepNormal::enter_(params);
    mCheckVisibilityOnWakeUp = isRootAiParamINot5();
}

void StalEnemySleep::leave_() {
    SleepNormal::leave_();
    mCheckVisibilityOnWakeUp = false;
}

void StalEnemySleep::setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source) {
    if (source)
        mNoticeTargetPos.set(source->getLastPos());
}

bool StalEnemySleep::getNoticeTargetPos(sead::Vector3f* out) {
    if (!out)
        return false;
    out->set(mNoticeTargetPos);
    return true;
}

ksys::act::AwarenessSource* StalEnemySleep::findNoticeTarget(s32* out_sensor) {
    if (*mUseAwarenessWakeUp_s)
        return SleepNormal::findNoticeTarget(out_sensor);
    return nullptr;
}

void StalEnemySleep::loadParams_() {
    SleepNormal::loadParams_();
    getStaticParam(&mUseAwarenessWakeUp_s, "UseAwarenessWakeUp");
    getStaticParam(&mUseNoticeActiveWakeUp_s, "UseNoticeActiveWakeUp");
}

}  // namespace uking::ai
