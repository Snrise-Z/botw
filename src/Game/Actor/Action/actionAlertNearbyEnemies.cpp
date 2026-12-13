#include "Game/Actor/Action/actionAlertNearbyEnemies.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

AlertNearbyEnemies::AlertNearbyEnemies(const InitArg& arg)
    : PlayASForAnimalUnit(arg), mMessageSender(*getActor()) {}

// NON_MATCHING: the address of the second BaseProcLink is recomputed instead of being kept in a
// callee-saved register; the vtable stores, the destruction order and every call are identical.
AlertNearbyEnemies::~AlertNearbyEnemies() {}

bool AlertNearbyEnemies::init_(sead::Heap* heap) {
    return PlayASForAnimalUnit::init_(heap);
}

void AlertNearbyEnemies::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForAnimalUnit::enter_(params);
    mAlertTimer.reset(*mAlertTime_s);
}

void AlertNearbyEnemies::leave_() {
    uking::ai::emitNoise(0.0f, getActor(), true, false);
    PlayASForAnimalUnit::leave_();
}

void AlertNearbyEnemies::loadParams_() {
    PlayASForAnimalUnit::loadParams_();
    getStaticParam(&mAlertRange_s, "AlertRange");
    getStaticParam(&mAlertTime_s, "AlertTime");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mUseNoise_s, "UseNoise");
}

void AlertNearbyEnemies::calc_() {
    PlayASForAnimalUnit::calc_();

    if (mAlertTimer.value <= sead::Mathf::epsilon()) {
        ksys::act::BaseProcLink link;
        link.acquire(getActor(), false);

        ksys::act::Actor* actor = getActor();
        const sead::Vector3f pos = actor->getMtx().getTranslation();

        mMessageSender.mLock.lock();
        mMessageSender.mTargetLink.acquire(actor, false);
        mMessageSender.mSenderLink.acquire(actor, false);
        mMessageSender.mNoticeType = 1;
        mMessageSender.mPriority = 2;
        mMessageSender.mPos = pos;
        mMessageSender.mIsForce = false;
        mMessageSender.mLock.unlock();

        ksys::act::AwarenessInstance* awareness = getActor()->getAwareness();
        if (awareness) {
            uking::ai::IsEnemyOrAwarenessSearchTargetFilter filter;
            while (ksys::act::AwarenessSource* source =
                       awareness->getSourcePool().getNextSource(&filter)) {
                if (source->getDistance() < *mAlertRange_s) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
                    mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
                }
            }
            if (*mUseNoise_s)
                uking::ai::emitNoise(*mNoiseLevel_s, getActor(), true, false);
        }
    } else {
        mAlertTimer.update();
    }
}

}  // namespace uking::action
