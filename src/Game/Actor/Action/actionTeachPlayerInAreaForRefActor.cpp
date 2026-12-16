#include "Game/Actor/Action/actionTeachPlayerInAreaForRefActor.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::action {

// NON_MATCHING: ActorTimer's constructor initialises its timer to 1.0; the original leaves it
// at 0.0. The value is reset by sendAreaMessageToRefActor() before it is ever read.
TeachPlayerInAreaForRefActor::TeachPlayerInAreaForRefActor(const InitArg& arg)
    : ksys::act::ai::Action(arg), mTimer(mActor), mMessageSender(&mActor->getMessageTransceiver()) {
    mMessageSender.mProcLink.mLock.lock();
    mMessageSender.mProcLink.mLink.acquire(mActor, false);
    mMessageSender.mProcLink.mLock.unlock();
}

TeachPlayerInAreaForRefActor::~TeachPlayerInAreaForRefActor() = default;

bool TeachPlayerInAreaForRefActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: Actor::checkBasicSig is not decompiled yet so the calls go through the PLT and
// the compiler reloads the actor member; the generated code is otherwise equivalent.
void TeachPlayerInAreaForRefActor::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool in_area = mActor->checkBasicSig();
    mIsInArea = in_area;
    if (!in_area)
        return;

    const bool in_area_after = mActor->checkBasicSig();
    sendAreaMessageToRefActor();
    mIsInArea = in_area_after;
    if (!in_area_after)
        return;

    mActor->requestUpdate();
}

void TeachPlayerInAreaForRefActor::leave_() {
    ksys::act::ai::Action::leave_();
}

void TeachPlayerInAreaForRefActor::loadParams_() {
    getStaticParam(&mNextTimer_s, "NextTimer");
}

// NON_MATCHING: Actor::checkBasicSig is not decompiled yet so the calls go through the PLT and
// the compiler reloads the actor member; the generated code is otherwise equivalent.
void TeachPlayerInAreaForRefActor::calc_() {
    const bool in_area = mActor->checkBasicSig();
    if (!in_area) {
        mIsInArea = false;
        return;
    }

    if (!mIsInArea) {
        sendAreaMessageToRefActor();
    } else {
        mTimer.update();
        if (mTimer.getValue() <= sead::Mathf::epsilon())
            sendAreaMessageToRefActor();
    }

    mIsInArea = in_area;
    mActor->requestUpdate();
}

// NON_MATCHING: PlayerInfo::getSomeProcLink and the map object accessors are not decompiled yet
// so the calls go through the PLT, which changes register allocation. The logic is identical.
void TeachPlayerInAreaForRefActor::sendAreaMessageToRefActor() {
    ksys::act::BaseProcLink& player_link = uking::act::PlayerInfo::getSomeProcLink();

    mMessageSender.mProcLink.mLock.lock();
    mMessageSender.mProcLink.mLink = player_link;
    mMessageSender.mProcLink.mLock.unlock();

    ksys::map::Object* map_object = mActor->getMapObject();
    if (map_object) {
        ksys::map::ObjectLinkData* link_data = map_object->getLinkData();
        if (link_data) {
            sead::Buffer<ksys::map::Object*>& objects = link_data->mObjects;
            for (s32 i = 0, n = objects.size(); i < n; ++i) {
                ksys::act::ActorLinkConstDataAccess accessor;
                objects[i]->getActorWithAccessor(accessor);
                if (accessor.hasProc())
                    mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
            }
        }
    }

    mTimer.reset(*mNextTimer_s);
}

}  // namespace uking::action
