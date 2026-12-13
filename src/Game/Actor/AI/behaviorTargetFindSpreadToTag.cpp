#include "Game/Actor/AI/behaviorTargetFindSpreadToTag.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::behavior {

TargetFindSpreadToTag::TargetFindSpreadToTag(const InitArg& arg)
    : Behavior(arg), mSender(&mActor->getMessageTransceiver()) {}

TargetFindSpreadToTag::~TargetFindSpreadToTag() = default;

bool TargetFindSpreadToTag::init_(sead::Heap* heap) {
    return true;
}

// NON_MATCHING: the empty-tag short-circuit keeps the terminating-character constant in a
// different callee-saved register and the match-handling block is laid out before the loop body,
// which grows the stack frame by 16 bytes; the operations performed are identical.
void TargetFindSpreadToTag::enter() {
    auto* target_link = uking::ai::getEnemyTargetLink(mActor);
    auto* target_pos = uking::ai::getEnemyTargetPos(mActor);

    auto& payload = mSender.mPayload;
    payload.mLock.lock();
    if (target_link)
        payload.targetLink = *target_link;
    else
        payload.targetLink.reset();
    payload.senderLink.acquire(mActor, false);
    payload.value = 0;
    payload.command = 2;
    payload.targetPos = *target_pos;
    payload.flag = 0;
    payload.mLock.unlock();

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    const s32 num = link_data->mObjects.size();
    for (s32 i = 0; i < num; ++i) {
        ksys::map::Object* other = link_data->mObjects[i];
        if (!other)
            continue;
        if (mTagName.isEmpty() || sead::SafeString(other->getUnitConfigName()) == mTagName) {
            ksys::act::ActorLinkConstDataAccess accessor;
            other->getActorWithAccessor(accessor);
            if (accessor.hasProc())
                mSender.sendMessageToAccessor(accessor, true);
        }
    }
}

void TargetFindSpreadToTag::calc() {}

void TargetFindSpreadToTag::leave() {}

void TargetFindSpreadToTag::loadParams() {
    getString(&mTagName, "TagName");
}

}  // namespace uking::behavior
