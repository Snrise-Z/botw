#include "Game/Actor/AI/behaviorTargetFindSpreadToTag.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::behavior {

TargetFindSpreadToTag::TargetFindSpreadToTag(const InitArg& arg)
    : Behavior(arg), mSender(*mActor) {}

// NON_MATCHING: the compiler recomputes the address of the sender's second link for its reset
// instead of keeping it in a second callee-saved register, so the saved-register set and frame
// layout differ; the destructor performs identical operations.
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

    mSender.mLock.lock();
    if (target_link)
        mSender.mTargetLink = *target_link;
    else
        mSender.mTargetLink.reset();
    mSender.mSenderLink.acquire(mActor, false);
    mSender.mNoticeType = 0;
    mSender.mPriority = 2;
    mSender.mPos = *target_pos;
    mSender.mIsForce = false;
    mSender.mLock.unlock();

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
