#include "Game/Actor/AI/aiAssassinShooterJuniorAzitoRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

AssassinShooterJuniorAzitoRoot::AssassinShooterJuniorAzitoRoot(const InitArg& arg)
    : RememberMesOneActorEnemyRoot(arg), mBroadCast(*getActor()), mEnemyNotice(*getActor()) {}

// NON_MATCHING: the compiler recomputes the address of the second payload link instead of holding
// it in a saved value and schedules the vtable stores differently, so the frame is one slot smaller
// (the same codegen difference as MessageSenderEnemyNotice's destructor). Codegen only.
AssassinShooterJuniorAzitoRoot::~AssassinShooterJuniorAzitoRoot() = default;

bool AssassinShooterJuniorAzitoRoot::init_(sead::Heap* heap) {
    return RememberMesOneActorEnemyRoot::init_(heap);
}

void AssassinShooterJuniorAzitoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    RememberMesOneActorEnemyRoot::enter_(params);
    sendMessageToPreActorsByUnitConfigName(nullptr);
}

void AssassinShooterJuniorAzitoRoot::leave_() {
    RememberMesOneActorEnemyRoot::leave_();
}

void AssassinShooterJuniorAzitoRoot::loadParams_() {
    RememberMesOneActorEnemyRoot::loadParams_();
}

// NON_MATCHING: the compiler assigns the lock pointer to a different saved value and needs one
// fewer saved value than the original, so the stack frame is one slot smaller; the sequence of
// operations is identical. Codegen only.
void AssassinShooterJuniorAzitoRoot::calc_() {
    auto* child = getCurrentChild();
    RememberMesOneActorEnemyRoot::calc_();
    if (child == getCurrentChild())
        return;

    if (!isCurrentChild("リアクション"))
        return;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto& parts = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), mRememberKey_s);
    if (!parts.hasProc())
        return;

    auto* target_link = getEnemyTargetLink(mActor);
    auto* target_pos = getEnemyTargetPos(mActor);

    mEnemyNotice.mLock.lock();
    if (target_link)
        mEnemyNotice.mTargetLink = *target_link;
    else
        mEnemyNotice.mTargetLink.reset();
    mEnemyNotice.mSenderLink.acquire(mActor, false);
    mEnemyNotice.mNoticeType = 0;
    mEnemyNotice.mPriority = 2;
    mEnemyNotice.mPos = *target_pos;
    mEnemyNotice.mIsForce = false;
    mEnemyNotice.mLock.unlock();

    mEnemyNotice.sendMessageToProcLink(&parts, true);
}

// NON_MATCHING: the compiler keeps the current linked object in a saved value instead of reloading
// it from the object list, which changes the register allocation and the frame layout; the
// operations performed are identical. Codegen only.
void AssassinShooterJuniorAzitoRoot::sendMessageToPreActorsByUnitConfigName(const char* name) {
    mBroadCast.mPayload.lock.lock();
    mBroadCast.mPayload.link.acquire(mActor, false);
    mBroadCast.mPayload.lock.unlock();

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    for (ksys::map::Object* other : link_data->mObjects) {
        if (!other)
            continue;
        const char* unit_config_name = other->getUnitConfigName();
        if (name == nullptr || sead::SafeString(unit_config_name) == name) {
            ksys::act::ActorLinkConstDataAccess accessor;
            other->getActorWithAccessor(accessor);
            if (accessor.hasProc())
                mBroadCast.sendMessageToAccessor(accessor, true);
        }
    }
}

}  // namespace uking::ai
